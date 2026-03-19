simple rootkit to overwrite readir function used by ls to remove the secret file from the output list

```bash
ls                                                                              
compile.sh  normal_file1.txt  normal_file2.txt  README.md  rootkit.c  rootkit.so  secret_hacker_file.txt
```

with rootkit:
```bash
LD_PRELOAD=./rootkit.so ls
compile.sh  normal_file1.txt  normal_file2.txt  rootkit.c  rootkit.so
```

How to compile rootkit.c
```bash
gcc -Wall -fPIC -shared -o rootkit.so rootkit.c -ldl
```

or `compile.sh` if you are too lazy

### LD_PRELOAD Rootkit: Critical Edge Cases & Limitations

* **Statically Linked Binaries:** Binaries compiled with `gcc -static` (or built with languages like Go) bake their libraries directly into the executable. They don't use the dynamic linker, rendering `LD_PRELOAD` completely useless.
* **SUID/SGID Protections:** To prevent trivial privilege escalation, the dynamic linker actively strips the `LD_PRELOAD` variable when executing binaries with elevated privileges (like `sudo` or `passwd`).
* **Direct System Calls:** If a program bypasses `libc` user-space wrappers (like `readdir`) and invokes kernel syscalls directly (e.g., calling `getdents64` via raw Assembly), your hook is entirely bypassed.
* **Infinite Recursion Traps:** Calling standard C functions inside your hook that inadvertently rely on the function you hooked (e.g., using `printf` inside a `malloc` hook) will cause an infinite loop and an immediate Segmentation Fault.
* **Temporary Scope vs. Persistence:** The `LD_PRELOAD` environment variable only survives for that single command. For system-wide, persistent hooking, attackers must write the `.so` path into `/etc/ld.so.preload`.
