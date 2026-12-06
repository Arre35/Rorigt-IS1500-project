#ifndef PERFORMANCE_H
#define PERFORMANCE_H

typedef struct {
    int cycles;
    int instret;
    int mem_instret;
    int icache_miss;
    int dcache_miss;
    int icache_stalls;
    int dcache_stalls;
    int datahaz_stalls;
    int alu_stalls;
} PerformanceData;

void reset_perf_regs();
PerformanceData read_perf_regs();
static void print_float(float f, int decimals);
static void print_ratio(float r);
void print_performance_data(PerformanceData *data);

#endif