#include "utils.h"

int check_0(int exp , const char *msg) {
    if (exp == 0) 
      return exp;
    perror(msg);
    exit(EXIT_FAILURE);
}

int check_1(int exp , const char *msg) {
    if (exp == 1) {
      return exp;
    }
    printf("check_1: exp = %d, msg=%s\n", exp, msg);  
    exit(EXIT_FAILURE);
}

int check_POS(int exp , const char *msg) {
    if (exp > 0) 
      return exp;
    perror(msg);
    exit(EXIT_FAILURE);
}

int check(int exp , const char *msg) {
    if (exp != -1) 
      return exp;
    perror(msg);
    exit(EXIT_FAILURE);
}
