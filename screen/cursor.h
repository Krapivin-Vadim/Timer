#pragma once
#include "constants.h"

typedef struct Cursor
{
  unsigned char cursor;
  void (*move_left)(struct Cursor *);
  void (*move_right)(struct Cursor *);
} Cursor;

Cursor *cursor_constructor();
