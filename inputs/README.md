# Inputs

Put these four files here. They are never committed (`.gitignore`). `dvc doctor` checks them against the
SHA-256 values in `config/inputs.tsv`.

| file | where it comes from |
|---|---|
| `SLUS_200.01` | root of the disc image `PS2 - DVC Build.bin` in `The Da Vinci Code (Apr 18, 2006 prototype).7z` |
| `COREC.BIN` | same disc, root |
| `CORED.BIN` | same disc, root |
| `XMAP.TXT` | same disc, root |

The disc image is MODE1/2048, so 7-Zip lists and extracts its files directly:

```
7z e "PS2 - DVC Build.bin" SLUS_200.01 COREC.BIN CORED.BIN XMAP.TXT -o<this folder>
```

Set `DVC_INPUTS` to use a folder elsewhere.
