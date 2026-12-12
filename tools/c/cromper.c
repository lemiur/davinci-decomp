/* Compiling through the decomp.me compile service (cromper) that runs in WSL.
 * The compilers stay inside WSL: this sends source text to cromper's /compile and receives the object. */
#include "dvc.h"

#include <windows.h>
#include <winhttp.h>

static int http(const char *method, const char *url, const char *body, size_t len, Blob *resp, int *status, Str *err)
{
	wchar_t wurl[1024], host[256], path[1024];
	URL_COMPONENTS uc;
	HINTERNET s = NULL, c = NULL, r = NULL;
	DWORD code = 0, codesz = sizeof code, avail;
	Str buf = {0};
	int ok = -1;
	MultiByteToWideChar(CP_UTF8, 0, url, -1, wurl, 1024);
	memset(&uc, 0, sizeof uc);
	uc.dwStructSize = sizeof uc;
	uc.lpszHostName = host;
	uc.dwHostNameLength = 256;
	uc.lpszUrlPath = path;
	uc.dwUrlPathLength = 1024;
	if (!WinHttpCrackUrl(wurl, 0, 0, &uc)) {
		sb_printf(err, "bad URL %s", url);
		return -1;
	}
	s = WinHttpOpen(L"dvc", WINHTTP_ACCESS_TYPE_NO_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
	if (!s)
		goto fail;
	WinHttpSetTimeouts(s, 3000, 3000, 30000, 300000);
	c = WinHttpConnect(s, host, uc.nPort, 0);
	if (!c)
		goto fail;
	r = WinHttpOpenRequest(c, method[0] == 'P' ? L"POST" : L"GET", path, NULL, WINHTTP_NO_REFERER,
	                       WINHTTP_DEFAULT_ACCEPT_TYPES, uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
	if (!r)
		goto fail;
	if (!WinHttpSendRequest(r, body ? L"Content-Type: application/json\r\n" : WINHTTP_NO_ADDITIONAL_HEADERS,
	                        body ? (DWORD)-1L : 0, (LPVOID)body, (DWORD)len, (DWORD)len, 0))
		goto fail;
	if (!WinHttpReceiveResponse(r, NULL))
		goto fail;
	WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &code,
	                    &codesz, WINHTTP_NO_HEADER_INDEX);
	while (WinHttpQueryDataAvailable(r, &avail) && avail) {
		DWORD got = 0;
		size_t at = buf.len;
		sb_putn(&buf, "", 0);
		buf.s = xrealloc(buf.s, buf.len + avail + 1);
		buf.cap = buf.len + avail + 1;
		if (!WinHttpReadData(r, buf.s + at, avail, &got))
			goto fail;
		buf.len += got;
		buf.s[buf.len] = 0;
	}
	resp->data = (u8 *)(buf.s ? buf.s : xstrdup(""));
	resp->size = buf.len;
	*status = (int)code;
	ok = 0;
	goto done;
fail:
	sb_printf(err, "cannot reach %s (Windows error %lu)", url, GetLastError());
	sb_free(&buf);
done:
	if (r)
		WinHttpCloseHandle(r);
	if (c)
		WinHttpCloseHandle(c);
	if (s)
		WinHttpCloseHandle(s);
	return ok;
}

static void json_escape(Str *out, const char *s, size_t n, int *nonascii)
{
	size_t i;
	sb_putc(out, '"');
	for (i = 0; i < n; i++) {
		u8 c = (u8)s[i];
		if (c == '"' || c == '\\') {
			sb_putc(out, '\\');
			sb_putc(out, (char)c);
		} else if (c == '\n')
			sb_puts(out, "\\n");
		else if (c == '\r')
			sb_puts(out, "\\r");
		else if (c == '\t')
			sb_puts(out, "\\t");
		else if (c < 0x20 || c >= 0x7f) {
			if (c >= 0x80)
				(*nonascii)++;
			sb_printf(out, "\\u%04x", c);
		} else
			sb_putc(out, (char)c);
	}
	sb_putc(out, '"');
}

/* The string value of a top-level key, unescaped (\uXXXX as UTF-8). Returns 0 when present. */
static int json_string(const char *json, const char *key, Str *out)
{
	char pat[64];
	const char *p;
	snprintf(pat, sizeof pat, "\"%s\"", key);
	p = strstr(json, pat);
	if (!p)
		return -1;
	p += strlen(pat);
	while (*p == ' ' || *p == ':' || *p == '\n' || *p == '\r' || *p == '\t')
		p++;
	if (*p != '"')
		return -1;
	for (p++; *p && *p != '"'; p++) {
		if (*p != '\\') {
			sb_putc(out, *p);
			continue;
		}
		p++;
		switch (*p) {
		case 'n': sb_putc(out, '\n'); break;
		case 'r': sb_putc(out, '\r'); break;
		case 't': sb_putc(out, '\t'); break;
		case 'b': sb_putc(out, '\b'); break;
		case 'f': sb_putc(out, '\f'); break;
		case 'u': {
			unsigned v = 0;
			if (sscanf(p + 1, "%4x", &v) != 1)
				return -1;
			p += 4;
			if (v < 0x80)
				sb_putc(out, (char)v);
			else if (v < 0x800) {
				sb_putc(out, (char)(0xc0 | v >> 6));
				sb_putc(out, (char)(0x80 | (v & 63)));
			} else {
				sb_putc(out, (char)(0xe0 | v >> 12));
				sb_putc(out, (char)(0x80 | ((v >> 6) & 63)));
				sb_putc(out, (char)(0x80 | (v & 63)));
			}
			break;
		}
		case 0: return -1;
		default: sb_putc(out, *p); break;
		}
	}
	return 0;
}

static int json_true(const char *json, const char *key)
{
	char pat[64];
	const char *p;
	snprintf(pat, sizeof pat, "\"%s\"", key);
	p = strstr(json, pat);
	if (!p)
		return 0;
	p += strlen(pat);
	while (*p == ' ' || *p == ':')
		p++;
	return !strncmp(p, "true", 4);
}

static int b64val(int c)
{
	if (c >= 'A' && c <= 'Z') return c - 'A';
	if (c >= 'a' && c <= 'z') return c - 'a' + 26;
	if (c >= '0' && c <= '9') return c - '0' + 52;
	if (c == '+') return 62;
	if (c == '/') return 63;
	return -1;
}

static void b64decode(const char *s, Blob *out)
{
	size_t n = strlen(s), i;
	u32 acc = 0;
	int bits = 0;
	out->data = xmalloc(n * 3 / 4 + 4);
	out->size = 0;
	for (i = 0; i < n; i++) {
		int v = b64val((u8)s[i]);
		if (v < 0)
			continue;
		acc = acc << 6 | (u32)v;
		bits += 6;
		if (bits >= 8) {
			bits -= 8;
			out->data[out->size++] = (u8)(acc >> bits);
		}
	}
}

static int wake(Str *err)
{
	const char *cmd = config_get_opt("cromper_start");
	int rc;
	if (!cmd)
		return -1;
	fprintf(stderr, "dvc: cromper not answering; starting it: %s\n", cmd);
	fflush(stderr);
	rc = system(cmd);
	if (rc)
		sb_printf(err, "'%s' exited with %d", cmd, rc);
	return rc;
}

static int request(const char *method, const char *path, const char *body, size_t len, Blob *resp, int *status, Str *err)
{
	const char *base = config_get("cromper");
	size_t n = strlen(base);
	char *url = xmalloc(n + strlen(path) + 2);
	int rc;
	sprintf(url, "%s%s%s", base, n && base[n - 1] == '/' ? "" : "/", path);
	rc = http(method, url, body, len, resp, status, err);
	if (rc) {
		Str e2 = {0};
		if (!wake(&e2)) {
			sb_clear(err);
			rc = http(method, url, body, len, resp, status, err);
		} else if (e2.len)
			sb_printf(err, "; %s", e2.s);
		sb_free(&e2);
	}
	free(url);
	return rc;
}

int cromper_compile(const char *code, size_t len, const char *flags, Blob *obj, Str *err)
{
	return compile_with(config_get("compiler"), code, len, flags, obj, err);
}

int compile_with(const char *compiler, const char *code, size_t len, const char *flags, Blob *obj, Str *err)
{
	Str body = {0}, val = {0};
	Blob resp;
	int status = 0, nonascii = 0, rc = -1;
	sb_puts(&body, "{\"compiler_id\": ");
	json_escape(&body, compiler, strlen(compiler), &nonascii);
	sb_puts(&body, ", \"compiler_flags\": ");
	json_escape(&body, flags, strlen(flags), &nonascii);
	sb_puts(&body, ", \"code\": ");
	nonascii = 0;
	json_escape(&body, code, len, &nonascii);
	sb_puts(&body, ", \"context\": \"\", \"function\": \"\", \"libraries\": []}");
	if (nonascii)
		warn("%d non-ASCII bytes in the source are sent as Latin-1 characters", nonascii);
	if (request("POST", "compile", body.s, body.len, &resp, &status, err))
		goto done;
	if (status != 200) {
		sb_printf(err, "cromper answered HTTP %d: %.400s", status, (const char *)resp.data);
		goto done;
	}
	if (!json_true((const char *)resp.data, "success")) {
		if (json_string((const char *)resp.data, "error", err))
			sb_printf(err, "compile failed: %.400s", (const char *)resp.data);
		goto done;
	}
	if (json_string((const char *)resp.data, "elf_object", &val)) {
		sb_puts(err, "cromper response has no elf_object");
		goto done;
	}
	b64decode(val.s, obj);
	rc = 0;
done:
	sb_free(&body);
	sb_free(&val);
	return rc;
}

int cromper_check(Str *report)
{
	Blob resp;
	int status = 0;
	Str err = {0};
	char pat[128];
	if (request("GET", "compiler", NULL, 0, &resp, &status, &err)) {
		sb_printf(report, "%s", err.s);
		sb_free(&err);
		return -1;
	}
	if (status != 200) {
		sb_printf(report, "GET /compiler answered HTTP %d", status);
		return -1;
	}
	snprintf(pat, sizeof pat, "\"%s\"", config_get("compiler"));
	if (!strstr((const char *)resp.data, pat)) {
		sb_printf(report, "cromper has no compiler %s", config_get("compiler"));
		return -1;
	}
	sb_printf(report, "%s answers and has %s", config_get("cromper"), config_get("compiler"));
	return 0;
}
