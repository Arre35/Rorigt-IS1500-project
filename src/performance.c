/*
    Arvid Björne
*/

#include "performance.h"
#include "dtekv-lib.h"

void reset_perf_regs() {//Write 0 to all the registers
    asm volatile (
        
        "csrw mcycle, zero\n"
        "csrw minstret, zero\n"
        "csrw mhpmcounter3, zero\n"
        "csrw mhpmcounter4, zero\n"
        "csrw mhpmcounter5, zero\n"
        "csrw mhpmcounter6, zero\n"
        "csrw mhpmcounter7, zero\n"
        "csrw mhpmcounter8, zero\n"
        "csrw mhpmcounter9, zero\n"
        
        );
}

PerformanceData read_perf_regs() {
    PerformanceData data;
    asm volatile ( //Reads from register and stores it in 
        //the corresponding struct parameter variable %x in the Performance data here in C

        "csrr %0, mcycle\n"
        "csrr %1, minstret\n"
        "csrr %2, mhpmcounter3\n"
        "csrr %3, mhpmcounter4\n"
        "csrr %4, mhpmcounter5\n"
        "csrr %5, mhpmcounter6\n"
        "csrr %6, mhpmcounter7\n"
        "csrr %7, mhpmcounter8\n"
        "csrr %8, mhpmcounter9"

        :

        "=r"(data.cycles), //%0
        "=r"(data.instret), //%1
        "=r"(data.mem_instret), //so on..
        "=r"(data.icache_miss),
        "=r"(data.dcache_miss),
        "=r"(data.icache_stalls),
        "=r"(data.dcache_stalls),
        "=r"(data.datahaz_stalls),
        "=r"(data.alu_stalls)

    );

    return data;
}

static void print_float(float f, int decimals) {
    if (f < 0.0f) {
        print("-");
        f = -f;
    }
    int whole = (int)f;
    print_dec(whole);
    print(".");

    float rem = f - (float)whole;
    for (int i = 0; i < decimals; i++) {
        rem *= 10.0f;
        int digit = (int)rem;
        print_dec(digit);
        rem -= (float)digit;
    }
}

static void print_ratio(float r) {
    print_float(r, 4);
    print(" (");
    print_float(r * 100.0f, 2);
    print("%)");
}

void print_performance_data(PerformanceData *data) {
    print("---- Performance data ----");
    print("\nClock cycles (mcycle): ");
    print_dec(data->cycles);

    print("\nInstructions retired (minstret): "); 
    print_dec(data->instret);

    print("\nMemory instructions retired (mhpmcounter3): ");
    print_dec(data->mem_instret);

    print("\nI-cache misses (mhpmcounter4): ");
    print_dec(data->icache_miss);

    print("\nD-cache misses (mhpmcounter5): ");
    print_dec(data->dcache_miss);

    print("\nStalls due to I-cache misses (mhpmcounter6): ");
    print_dec(data->icache_stalls);

    print("\nStalls due to D-cache misses (mhpmcounter7): ");
    print_dec(data->dcache_stalls);

    print("\nStalls due to data hazards (mhpmcounter8): ");
    print_dec(data->datahaz_stalls);

    print("\nStalls due to ALU (mhpmcounter9): ");
    print_dec(data->alu_stalls);


    print("\n--------- Derived metrics ---------");
    float var1;
    float var2;

    print("\nExecution time (ms): ");
    print_dec(data->cycles / 30000);

    print("\nCycles per instruction (CPI): ");
    var1 = (float)data->cycles;
    var2 = (float)data->instret;
    print_float(var1/var2, 4);

    print("\nInstruction per cycle (IPC): ");
    print_float(var2/var1, 4);

    print("\nD-cache miss ratio: ");
    var1 = (float)data->dcache_miss;
    var2 = (float)data->mem_instret;
    print_ratio(var1/var2);

    print("\nD-cache hit ratio: ");
    print_ratio(1 - (var1/var2));

    print("\nI-cache miss ratio: ");
    var1 = (float)data->icache_miss;
    var2 = (float)data->instret;
    print_ratio(var1/var2);

    print("\nI-cache hit ratio: ");
    print_ratio(1 - (var1/var2));

    print("\nALU stall ratio: ");
    var1 = (float)data->alu_stalls;
    var2 = (float)data->cycles;
    print_ratio(var1/var2);

    print("\nMemory intensity: ");
    var1 = (float)data->mem_instret;
    var2 = (float)data->instret;
    print_ratio(var1/var2);

    print("\nHazard stall ratio: ");
    var1 = (float)data->datahaz_stalls;
    var2 = (float)data->cycles;
    print_ratio(var1/var2);

    print("\nCache misses (total): ");
    print_dec(data->icache_miss + data->dcache_miss);

    print("\n---------------------------------------\n");
}