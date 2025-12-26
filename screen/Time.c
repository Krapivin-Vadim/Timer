#include "Time.h"
#include "avr/io.h"
#include "cursor.h"
#include <stdlib.h>

void time_init(Time* time){
  DDRD |= (1 << PD2) | 
          (1 << PD3) |
          (1 << PD4) |
          (1 << PD5) |
          (1 << PD6) |
          (1 << PD7);

  DDRB |= ~(0);
  DDRC |= ~(0);
          
  time->time_arr[0] = &(time->hours);
  time->time_arr[1] = &(time->minutes);
  time->time_arr[2] = &(time->seconds);
}

void show_seconds(Time* time){
  unsigned char low = time->seconds % 10;
  unsigned char high = time->seconds / 10;
  PORTC = ((high & 7) << 4) | low & 15;
}

void show_minutes(Time* time){
  unsigned char low = time->minutes % 10;
  unsigned char high = time->minutes / 10;
    PORTB = ((high & 7) << 4) | low & 15;
}

void show_hours(Time* time){
  unsigned char low = time->hours % 10;
  unsigned char high = time->hours / 10;
    PORTD = ((high & 3) << 6) | (low & 15) << 2;
}

void show(Time* time){
  show_hours(time);
  show_minutes(time);
  show_seconds(time);
  
  
}

// void add_by_user(Time *time, unsigned char id){
//   if (*time->time_arr[id] < 59){
//     (*time->time_arr[id])++;
//   }
//   else{
//     (*time->time_arr[id]) = 0;
//   }
// }

// void sub_by_user(Time *time, unsigned char id){
//   if (*time->time_arr[id] > 0){
//     (*time->time_arr[id])--;
//   }
//   else{
//     if (id != 2){
//       (*time->time_arr[id]) = 59;
//     }
//     else{
//       (*time->time_arr[id]) = 23;
//     }
//   }
// }

void add_by_user(Time *time, unsigned char id){
  if (id == 0){
    if ((*time->time_arr[id]) < 23){
      (*time->time_arr[id])++;
    }
    else{
      (*time->time_arr[id]) = 0;
    }
  }
  else{
    if ((*time->time_arr[id]) < 59){
      (*time->time_arr[id])++;
    }
    else{
      (*time->time_arr[id]) = 0;
    }
  }
}

void sub_by_user(Time *time, unsigned char id){
  if (id == 0){
    if ((*time->time_arr[id]) > 0){
      (*time->time_arr[id])--;
    }
    else{
      (*time->time_arr[id]) = 23;
    }
  }
  else{
    if ((*time->time_arr[id]) > 0){
      (*time->time_arr[id])--;
    }
    else{
      (*time->time_arr[id]) = 59;
    }
  }
}

void sub(Time* time){
  if (time->seconds > 0){
    time->seconds--;
  }
  else if (time->minutes > 0){
    time->minutes--;
    time->seconds = 59;
  }
  else if(time->hours > 0){
    time->hours--;
    time->minutes = 59;
    time->seconds = 59;
  }
}

Time* time_constructor(){
  Time* time = malloc(sizeof(Time));
  time->add_by_user = add_by_user;
  time->show = show;
  time->sub = sub;
  time->sub_by_user = sub_by_user;
  time->init = time_init;
  return time;
}