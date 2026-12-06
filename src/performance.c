/*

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
    asm volatile ( //Reads from register %0 (placeholder) and stores it in 
        //the corresponding struct parameter in the Performance data here in C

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

void print_performance_data(PerformanceData *data) {
    print("---- Performance data ----\n");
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
}