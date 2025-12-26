#pragma once

typedef struct Time
{
  unsigned char seconds;
  unsigned char minutes;
  unsigned char hours;
  unsigned char* time_arr[3];
  void (*add_by_user)(struct Time *, unsigned char);
  void (*sub_by_user)(struct Time *, unsigned char);
  void (*sub)(struct Time *);
  void (*show)(struct Time *);
  void (*init)(struct Time *);
} Time;

Time* time_constructor();