#include "cursor.h"
#include <stdlib.h>

void move_left(Cursor* cursor){
  if(cursor->cursor > 0){
    cursor->cursor--;
  }
}

void move_right(Cursor* cursor){
  if(cursor->cursor < 5){
    cursor->cursor++;
  }
}

Cursor* cursor_constructor(){
  Cursor* cursor = malloc(sizeof(Cursor));
  cursor->cursor = 0;
  cursor->move_left = move_left;
  cursor->move_right = move_right;
  return cursor;
}