#include <string.h>
#include <stdio.h>
#include "thuna.h" 

char *save_ptr;


int powInt(int base, int exp){
  if(exp == 0){
    return 1;
  }
  int n = base;
  for(int i = 1; i < exp; i++){
    n *= base;
  }
  return n;
}

char *strtokAvoid(char *s, char *delim, int shouldAvoid){
  char *end;

  if(s == NULL)
    s = save_ptr;

  if(*s == '\0'){
    save_ptr = s;
    return NULL;
  }
  

  s += strspn(s, delim);
  if(*s == '\0'){
    save_ptr = s;
    return NULL;
  }

  end = s + strcspn(s, delim);
  if(*end == '\0'){
    save_ptr = end;
    return s;
  }


  *end = '\0';
  save_ptr = end + 1;

  return s;
}
