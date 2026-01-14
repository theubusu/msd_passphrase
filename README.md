## Dump firmware passphrase (for MSD file) from rooted Samsung TV using [samyGOso](https://forum.samygo.tv/viewtopic.php?t=6186)

- get toolchain from http://download.samygo.tv/Toolchains/
- compile: `arm-v7a8v3r1-linux-gnueabi-gcc -shared -fPIC -o getpassphrase.so getpassphrase.c`
- copy .so file to rwcommon or /tmp
- inject: `./samyGOso -T -l /mtd_rwcommon/getpassphrase.so -r`
- check log: `cat /tmp/passphrase_dump.log`

### example for T-MST14DEUC:
```
== Passphrase dumper INIT! ==
FOUND passPhrase function at: 0x0x18703b4
passPhrase returned: 0x0xbe156c40
Data pointer: 0x0x3192cd0, Size: 20
Returned passphrase (20 bytes):
d145f1d55aee3ef520d194e1275b429c580baacb
Binary dump saved to /tmp/passphrase.bin
== Passphrase dumper END! ==
```