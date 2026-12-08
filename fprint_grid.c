#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#ifdef WIN32
#include <io.h>
#else
#include <unistd.h>
#ifndef CYGWIN
#define O_BINARY 0
#endif
#endif

#define LINEFEED 0x0a

#define MAX_FILENAME_LEN 256
static char filename[MAX_FILENAME_LEN];

static char usage[] = "usage: fprint_grid (-theme_words) (-blocks) (-verbose) filename\n";
static char couldnt_open[] = "couldn't open %s\n";
static char couldnt_get_status[] = "couldn't get status of %s\n";

static char malloc_failed[] = "malloc of %d bytes failed\n";
static char read_failed[] = "%s: read of %d bytes failed\n";

#define MAX_WORD_LEN 20
char word[MAX_WORD_LEN+1];
int word_len_counts[MAX_WORD_LEN-2];

static void GetLine(FILE *fptr,char *line,int *line_len,int maxllen);
int read_grid(char *filename,char **in_buf_pt,int *width_pt,int *height_pt,int lower,int upper);
void compress(char *in_buf,int width,int height);

int main(int argc,char **argv)
{
  int m;
  int n;
  int retval;
  char *in_buf;
  int curr_arg;
  bool bThemeWords;
  bool bBlocks;
  bool bVerbose;
  FILE *fptr0;
  int filename_len;
  int width;
  int height;
  int chara;
  int theme_letters;
  int blocks;

  if ((argc < 2) || (argc > 5)) {
    printf(usage);
    return 1;
  }

  bThemeWords = false;
  bBlocks = false;
  bVerbose = false;

  for (curr_arg = 1; curr_arg < argc; curr_arg++) {
    if (!strcmp(argv[curr_arg],"-theme_words"))
      bThemeWords = true;
    else if (!strcmp(argv[curr_arg],"-blocks"))
      bBlocks = true;
    else if (!strcmp(argv[curr_arg],"-verbose"))
      bVerbose = true;
    else
      break;
  }

  if (argc - curr_arg != 1) {
    printf(usage);
    return 2;
  }

  if (bThemeWords && bBlocks) {
    printf("can't specify -theme_words and -blocks\n");
    return 3;
  }

  if ((fptr0 = fopen(argv[curr_arg],"r")) == NULL) {
    printf(couldnt_open,argv[curr_arg]);
    return 4;
  }

  for ( ; ; ) {
    GetLine(fptr0,filename,&filename_len,MAX_FILENAME_LEN);

    if (feof(fptr0))
      break;

    printf("%s\n",filename);

    retval = read_grid(filename,&in_buf,&width,&height,0,0);

    if (retval) {
      printf("read_grid(() of %s failed: %d\n",filename,retval);
      return 5;
    }

    compress(in_buf,width,height);

    theme_letters = 0;
    blocks = 0;

    for (m = 0; m < height; m++) {
      printf("  ");

      for (n = 0; n < width; n++) {
        chara = in_buf[m * width + n];

        if ((chara >= 'A') && (chara <= 'Z'))
          theme_letters++;
        else if (chara == '.')
          blocks++;

        if (bThemeWords) {
          if ((chara >= 'A') && (chara <= 'Z'))
            ;
          else
            chara = ' ';
        }
        else if (bBlocks) {
          if (chara != '.')
            chara = ' ';
        }

        putchar(chara);
      }

      putchar(0x0a);
    }

    free(in_buf);

    if (bVerbose)
      printf("  theme_letters = %d, blocks = %d\n",theme_letters,blocks);
  }

  return 0;
}

static void GetLine(FILE *fptr,char *line,int *line_len,int maxllen)
{
  int chara;
  int local_line_len;

  local_line_len = 0;

  for ( ; ; ) {
    chara = fgetc(fptr);

    if (feof(fptr))
      break;

    if (chara == '\n')
      break;

    if (local_line_len < maxllen - 1)
      line[local_line_len++] = (char)chara;
  }

  line[local_line_len] = 0;
  *line_len = local_line_len;
}
