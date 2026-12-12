#ifndef MW_RUNTIME_H
#define MW_RUNTIME_H

typedef void (*Initializer)(void);
typedef void (*Destructor)(void*, int);

typedef struct ExceptionTableIndex
{
	char* function_address;
	unsigned int function_size;
	char* exception_table;
} ExceptionTableIndex;

#ifdef __cplusplus
extern "C" {
#endif

extern Initializer __static_init[];
extern Initializer __static_init_end[];
extern ExceptionTableIndex __exception_table_start__[];
extern ExceptionTableIndex __exception_table_end__[];

void __initialize_cpp_rts(Initializer*, Initializer*, ExceptionTableIndex*, ExceptionTableIndex*);
void __destroy_global_chain(void);

#ifdef __cplusplus
}
#endif

#endif
