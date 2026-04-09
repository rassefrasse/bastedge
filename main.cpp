#include <stdio.h>
#include <time.h>

struct Resources{
  int gold;
  int lumber;
  int food;
};

struct Rates{
  int gold_per_tick;
  int lumber_per_tick;
  int food_per_tick;
};

Resources res = {0, 0, 0};
Rates rates = {3, 2, 1};

void tick(Rates& rates, Resources& res){
  res.gold += rates.gold_per_tick;
  res.lumber += rates.lumber_per_tick;
  res.food += rates.food_per_tick; 
};

 double get_time(){
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec + t.tv_nsec / 1e9;
    
};

int main(){
  
  double last_tick = get_time();
  double tick_rate = 1.0;
  
  while (1) {
    double now = get_time();
    double delta = now - last_tick;

    if (delta >= tick_rate){
      last_tick = now;
      tick(rates, res);
      printf("\rGold: %d | Lumber: %d | Food: %d   ", res.gold, res.lumber, res.food);
      fflush(stdout);
    }
  }
  
  return 0;
};
