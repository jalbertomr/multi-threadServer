/**
 *  createfilledfile.c
 *  create a file [arg 1] filled with the text [arg 2] with size [arg 3]
 *  with carriage return on column 80.
 *
 *  autor: Jose Alberto Martinez Rodriguez
 *
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char** argv) {
  const char *filename = argv[1];
  const char *str = argv[2];
  const int filesize = atoi(argv[3]);

  if (argc < 3) {
    printf("usage: %s <filename> <text to repeat in file> <size of file bytes>\n", argv[0]);
    return 1;
  }
     
  printf("filename to create:%s\n", filename);
  printf("filled with:%s\n", str);
  printf("size of file:%d\n", filesize);
 
  FILE *f = fopen(filename, "w"); // open for writing
  if (!f) {
    printf("Error opening file!\n");
    return 1;
  }

  size_t slen = strlen(str);
  char linebuf[80] = {0};
  char buf[filesize];
  size_t filled = 0;

  // Fill linebuf with str repeated 
  while (filled < sizeof(linebuf) - 1) {
    size_t n = slen < sizeof(linebuf) - filled ? slen : sizeof(linebuf) - filled;
    memcpy(linebuf + filled, str, n);
    filled += n;
  }
  linebuf[80] = '\n';

  filled = 0;
  slen = strlen(linebuf);
  // Fill buffer with linebuf repeated
  while (filled < sizeof(buf)) {
    size_t n = slen < sizeof(buf) - filled ? slen : sizeof(buf) - filled;
    memcpy(buf + filled, linebuf, n);
    filled += n;
  }

  fwrite(buf, 1, filesize, f);
  fclose(f);
}
