/* Stand-in for NanoVNA-F's nanovna.h, holding only the declarations the port
   uses, so the port can be compile-checked on a desktop. Not used on device. */
#include <stdint.h>
#define TRUE 1
#define FALSE 0
#define SWEEP_POINTS 301
#define SAVEAREA_MAX 5
#define BANK1_LCD_D 0x60020000u
#define CAL_LOAD 0
#define CAL_OPEN 1
#define CAL_SHORT 2
#define CAL_THRU 3
#define CAL_ISOLN 4
#define CALSTAT_APPLY (1 << 8)
enum { ST_START, ST_STOP, ST_CENTER, ST_SPAN, ST_CW };
typedef struct { int32_t magic, _frequency0, _frequency1; int16_t _sweep_points; uint16_t _cal_status; } properties_t;
extern float measured[2][SWEEP_POINTS][2];
extern uint32_t frequencies[SWEEP_POINTS];
extern int16_t sweep_points;
extern uint16_t cal_status;
extern int8_t sweep_enabled;
extern int16_t lastsaveid;
void set_sweep_frequency(int type, int frequency);
void cal_collect(int type);
void cal_done(void);
int caldata_save(int id);
int caldata_recall(int id);
const properties_t *caldata_ref(int id);
void sweep(void);
uint32_t osKernelSysTick(void);
