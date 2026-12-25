/* Written for this project (GPL-3.0) from the retail data; the file and its names follow emoose/re4 (src/game/sn_buf.c, CC0-1.0).
   A file of SN's libc between impure.c and libgcc's _exit.c. Only its variables are in retail: a counter or flag, and a pointer to a
   buffer of 80 bytes. No code uses them. */
char sn_buf[80] = {0};
int sn_buf_used = 0;
char *sn_buf_ptr = sn_buf;
