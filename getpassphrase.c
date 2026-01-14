#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <string.h>
#include <stdint.h>

#define LOG_FILE "/tmp/passphrase_dump.log"
#define BIN_FILE "/tmp/passphrase.bin"

#define log(fmt, ...) do { \
    FILE *f = fopen(LOG_FILE, "a"); \
    if(f) { \
        fprintf(f, fmt, ##__VA_ARGS__); \
        fclose(f); \
    } \
} while(0)

//CBinaryString structure
typedef struct {
    void *vtable;        //vtable pointer
    char *data;          //data pointer
    uint32_t size;       //data size
    uint32_t capacity;   //capacity
} CBinaryString;

//function pointer to passPhrase
typedef void* (*passPhrase_fn_t)(void *this);

void lib_init(void *_h, const char *libpath)
{
    void *h;
    passPhrase_fn_t passPhrase;
    CBinaryString result;
    void *ret;
    char *data_ptr;
    int data_size;
    int i;
    FILE *f, *fhex;
    
    unlink(LOG_FILE);
    unlink(BIN_FILE);
    
    log("== Passphrase dumper INIT! ==\n");
    
	//load symbols from process
    h = dlopen(NULL, RTLD_LAZY);
    if(!h) {
        log("Error - dlopen failed! : %s\n", dlerror());
        return;
    }
    
	//find the DownloadConfig::passPhrase function
    passPhrase = (passPhrase_fn_t)dlsym(h, "_ZN14DownloadConfig10passPhraseEv");
    if(!passPhrase) {
        log("Error - could not find passPhrase function!! : %s\n", dlerror());
        dlclose(h);
        return;
    }
    log("FOUND passPhrase function at: 0x%p\n", passPhrase);
    
    memset(&result, 0, sizeof(result));
    
    //call the found function
    ret = passPhrase(&result);
    log("passPhrase returned: 0x%p\n", ret);
    
    data_ptr = result.data;
    data_size = result.size;
    
    log("Data pointer: 0x%p, Size: %d\n", data_ptr, data_size);
    
    if(data_ptr && data_size == 20) {
        log("Returned passphrase (%d bytes):\n", data_size);
        
        //log a hex dump of passphrase
        for(i = 0; i < data_size; i++) {
            log("%02x", (unsigned char)data_ptr[i]);
        }
        log("\n");
        
        //save bin dump
        f = fopen(BIN_FILE, "wb");
        if(f) {
            fwrite(data_ptr, 1, data_size, f);
            fclose(f);
            log("Binary dump saved to %s\n", BIN_FILE);
        }
		
    } else {
        log("Error - invalid returned data or size!\n");
    }
    
    log("== Passphrase dumper END! ==\n");
    dlclose(h);
}

void lib_deinit(void *_h)
{
    log("lib_deinit called\n");
}