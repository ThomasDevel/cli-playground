A manageable first version of xxd could:

1. Take a filename as a command-line argument.
2. Open it in binary mode and read 16 bytes at a time into an unsigned char array.
3. Print the byte offset, each byte as two hexadecimal digits, and an ASCII column. Print . for bytes outside the printable ASCII range.
4. Pad the hexadecimal column on the final, shorter row so the ASCII column stays aligned.
5. Handle an empty file, a missing file, and read errors.

https://manpages.debian.org/testing/xxd/xxd.1.en.html
