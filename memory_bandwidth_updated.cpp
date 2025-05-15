// memory_bandwidth_updated.cpp
// Usage:
//   Compile under different optimization levels to capture Round 1 compiler-flag comparisons:
//     g++ -std=c++17 -O0 memory_bandwidth_updated.cpp -o mem_O0
//     g++ -std=c++17 -O1 memory_bandwidth_updated.cpp -o mem_O1
//     g++ -std=c++17 -O2 memory_bandwidth_updated.cpp -o mem_O2
//     g++ -std=c++17 -O3 memory_bandwidth_updated.cpp -o mem_O3
//   Then run each binary and record the outputs.
//   To execute Rounds 3 & 4 under O2, simply run mem_O0 as they use attribute(optimize("O2")).

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <chrono>

uint64_t ARR_SIZE{0};
constexpr uint64_t TOTAL_BYTES = 10ULL * 1000 * 1000 * 1000; // 10 GB

// Allocate array of TYPE
template <typename TYPE>
TYPE* makeArray() {
    ARR_SIZE = TOTAL_BYTES / sizeof(TYPE);
    return new TYPE[ARR_SIZE];
}

// Free array
template <typename TYPE>
void reclaimArray(TYPE* arr) {
    delete[] arr;
}

// Warm array: fill with 1s
template <typename TYPE>
void warmArray(TYPE* arr) {
    printf("Warming %zu-byte array\n", sizeof(TYPE));
    for (uint64_t i = 0; i < ARR_SIZE; ++i) arr[i] = 1;
}

// POD structs for 128-bit and 256-bit reads
struct POD128 { uint64_t data[2]; };
struct POD256 { uint64_t data[4]; };

template <>
void warmArray<POD128>(POD128* arr) {
    printf("Warming 128-bit POD array\n");
    for (uint64_t i = 0; i < ARR_SIZE; ++i)
        arr[i].data[0] = arr[i].data[1] = 1;
}

template <>
void warmArray<POD256>(POD256* arr) {
    printf("Warming 256-bit POD array\n");
    for (uint64_t i = 0; i < ARR_SIZE; ++i)
        arr[i].data[0] = arr[i].data[1] =
        arr[i].data[2] = arr[i].data[3] = 1;
}

// --- Round 1 & 2: Summing & Bandwidth Measurement ---
template <typename TYPE>
float doWorkSum(TYPE* arr) {
    printf("→ Summing %zu-byte chunks\n", sizeof(TYPE));
    auto t1 = std::chrono::high_resolution_clock::now();
    uint64_t sum = 0;
    for (uint64_t i = 0; i < ARR_SIZE; ++i) sum += arr[i];
    auto t2 = std::chrono::high_resolution_clock::now();

    if (sum != ARR_SIZE) {
        printf("Error: sum=%lu, expected=%lu\n", sum, ARR_SIZE);
        exit(EXIT_FAILURE);
    }
    float sec = std::chrono::duration<float, std::milli>(t2 - t1).count() / 1000.0f;
    float gigs = (sizeof(TYPE) * (double)ARR_SIZE) / (1024.0 * 1024.0 * 1024.0);
    printf("  Time: %.3f s | Data: %.3f GB | BW: %.3f GB/s\n\n", sec, gigs, gigs/sec);
    return sec;
}

// --- Loop unrolling & O2 attribute ---
#ifdef __GNUC__
#define OPT_O2 __attribute__((optimize("O2")))
#else
#define OPT_O2
#endif

template <typename TYPE, size_t U>
OPT_O2
float doWorkSumUnroll(TYPE* arr) {
    printf("→ Summing with unroll×%zu (%zu-byte chunks)\n", U, sizeof(TYPE));
    auto t1 = std::chrono::high_resolution_clock::now();
    uint64_t sum = 0;
    uint64_t limit = ARR_SIZE - (ARR_SIZE % U);
    uint64_t i = 0;
    for (; i < limit; i += U) {
        #define STEP(k) sum += arr[i + k];
        if constexpr (U >= 1) STEP(0)
        if constexpr (U >= 2) STEP(1)
        if constexpr (U >= 3) STEP(2)
        if constexpr (U >= 4) STEP(3)
        if constexpr (U >= 5) STEP(4)
        if constexpr (U >= 6) STEP(5)
        if constexpr (U >= 7) STEP(6)
        if constexpr (U >= 8) STEP(7)
        if constexpr (U >= 9) STEP(8)
        if constexpr (U >= 10) STEP(9)
        if constexpr (U >= 11) STEP(10)
        if constexpr (U >= 12) STEP(11)
        if constexpr (U >= 13) STEP(12)
        if constexpr (U >= 14) STEP(13)
        if constexpr (U >= 15) STEP(14)
        if constexpr (U >= 16) STEP(15)
        #undef STEP
    }
    for (; i < ARR_SIZE; ++i) sum += arr[i];
    auto t2 = std::chrono::high_resolution_clock::now();

    if (sum != ARR_SIZE) {
        printf("Error: sum=%lu, expected=%lu\n", sum, ARR_SIZE);
        exit(EXIT_FAILURE);
    }
    float sec = std::chrono::duration<float, std::milli>(t2 - t1).count() / 1000.0f;
    float gigs = (sizeof(TYPE) * (double)ARR_SIZE) / (1024.0 * 1024.0 * 1024.0);
    printf("  Time: %.3f s | Data: %.3f GB | BW: %.3f GB/s\n\n", sec, gigs, gigs/sec);
    return sec;
}

// POD struct reads
template <typename POD, size_t CNT>
float doWorkStruct(POD* arr) {
    printf("→ Struct read %zubit (%zu bytes)\n", sizeof(POD)*8, sizeof(POD));
    auto t1 = std::chrono::high_resolution_clock::now();
    uint64_t sum = 0;
    for (uint64_t i = 0; i < ARR_SIZE; ++i) {
        POD tmp = arr[i];
        for (size_t j = 0; j < CNT; ++j) sum += tmp.data[j];
    }
    auto t2 = std::chrono::high_resolution_clock::now();

    uint64_t expected = ARR_SIZE * CNT;
    if (sum != expected) {
        printf("Error: sum=%lu, expected=%lu\n", sum, expected);
        exit(EXIT_FAILURE);
    }
    float sec = std::chrono::duration<float, std::milli>(t2 - t1).count() / 1000.0f;
    float gigs = (sizeof(POD) * (double)ARR_SIZE) / (1024.0 * 1024.0 * 1024.0);
    printf("  Time: %.3f s | Data: %.3f GB | BW: %.3f GB/s\n\n", sec, gigs, gigs/sec);
    return sec;
}

// Rounds 3 & 4: Max-finding and punning under O2
template <typename TYPE>
OPT_O2
float doWorkFindMaxO2(TYPE* arr) {
    printf("→ [O2] Finding max (%zu bytes)\n", sizeof(TYPE));
    auto t1 = std::chrono::high_resolution_clock::now();
    TYPE m = arr[0];
    for (uint64_t i = 1; i < ARR_SIZE; ++i)
        if (arr[i] > m) m = arr[i];
    auto t2 = std::chrono::high_resolution_clock::now();
    printf("  Max = %llu\n", (unsigned long long)m);
    float sec = std::chrono::duration<float, std::milli>(t2 - t1).count() / 1000.0f;
    printf("  Time: %.3f s\n\n", sec);
    return sec;
}

template <typename TYPE, size_t U>
OPT_O2
float doWorkFindMaxUnrollO2(TYPE* arr) {
    printf("→ [O2] Finding max unroll×%zu (%zu bytes)\n", U, sizeof(TYPE));
    auto t1 = std::chrono::high_resolution_clock::now();
    TYPE m = arr[0];
    uint64_t limit = ARR_SIZE - (ARR_SIZE % U);
    uint64_t i = 1;
    for (; i < limit; i += U) {
        for (size_t k = 0; k < U; ++k) {
            TYPE v = arr[i + k];
            if (v > m) m = v;
        }
    }
    for (; i < ARR_SIZE; ++i)
        if (arr[i] > m) m = arr[i];
    auto t2 = std::chrono::high_resolution_clock::now();
    printf("  Max = %llu\n", (unsigned long long)m);
    float sec = std::chrono::duration<float, std::milli>(t2 - t1).count() / 1000.0f;
    printf("  Time: %.3f s\n\n", sec);
    return sec;
}

// Round 4 – type punning under O2
template <typename WTYPE, size_t SUB>
OPT_O2
float doWorkPunningO2(uint8_t* arr) {
    printf("→ [O2] Punning to %zubit (%zu bytes) reads\n", sizeof(WTYPE)*8, sizeof(WTYPE));
    WTYPE* fake = reinterpret_cast<WTYPE*>(arr);
    uint64_t elems = ARR_SIZE / SUB;
    auto t1 = std::chrono::high_resolution_clock::now();
    uint64_t sum = 0;
    for (uint64_t i = 0; i < elems; ++i) {
        WTYPE buf = fake[i];
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&buf);
        for (size_t k = 0; k < SUB; ++k) sum += bytes[k];
    }
    auto t2 = std::chrono::high_resolution_clock::now();
    if (sum != ARR_SIZE) {
        printf("Error: sum=%lu, expected=%lu\n", sum, ARR_SIZE);
        exit(EXIT_FAILURE);
    }
    float sec = std::chrono::duration<float, std::milli>(t2 - t1).count() / 1000.0f;
    float gigs = (SUB * (double)elems) / (1024.0 * 1024.0 * 1024.0);
    printf("  Time: %.3f s | Data: %.3f GB | BW: %.3f GB/s\n\n", sec, gigs, gigs/sec);
    return sec;
}

int main() {
    // Round 1A: Baseline (uint8_t, -O0)
    {
        auto a8 = makeArray<uint8_t>();
        warmArray(a8);
        doWorkSum<uint8_t>(a8);
        reclaimArray(a8);
    }

    // Round 1B: Data-width scaling under -O0
    {
        auto a16 = makeArray<uint16_t>(); warmArray(a16); doWorkSum<uint16_t>(a16); reclaimArray(a16);
        auto a32 = makeArray<uint32_t>(); warmArray(a32); doWorkSum<uint32_t>(a32); reclaimArray(a32);
        auto a64 = makeArray<uint64_t>(); warmArray(a64); doWorkSum<uint64_t>(a64); reclaimArray(a64);
    }

    // Round 1C: Loop unrolling (uint8_t, -O0)
    {
        auto u2  = makeArray<uint8_t>(); warmArray(u2);  doWorkSumUnroll<uint8_t, 2>(u2);  reclaimArray(u2);
        auto u4  = makeArray<uint8_t>(); warmArray(u4);  doWorkSumUnroll<uint8_t, 4>(u4);  reclaimArray(u4);
        auto u8  = makeArray<uint8_t>(); warmArray(u8);  doWorkSumUnroll<uint8_t, 8>(u8);  reclaimArray(u8);
        auto u16 = makeArray<uint8_t>(); warmArray(u16); doWorkSumUnroll<uint8_t,16>(u16); reclaimArray(u16);
    }

    // Round 2: POD structs (128-bit & 256-bit, -O0)
    {
        auto s128 = makeArray<POD128>(); warmArray(s128); doWorkStruct<POD128,2>(s128); reclaimArray(s128);
        auto s256 = makeArray<POD256>(); warmArray(s256); doWorkStruct<POD256,4>(s256); reclaimArray(s256);
    }

    // Round 3: Best-combo under O2 (finding max & unrolled sum)
    {
        printf("===== Round 3: Best Combo (O2) =====\n");
        auto m64 = makeArray<uint64_t>();
        warmArray(m64);
        doWorkFindMaxO2<uint64_t>(m64);
        doWorkFindMaxUnrollO2<uint64_t,16>(m64);
        doWorkSumUnroll<uint64_t,16>(m64);
        reclaimArray(m64);
    }

    // Round 4: Type punning under O2
    {
        printf("===== Round 4: Type Punning (O2) =====\n");
        auto p8 = makeArray<uint8_t>(); warmArray(p8);
        doWorkPunningO2<uint16_t,2>(p8);
        doWorkPunningO2<uint32_t,4>(p8);
        doWorkPunningO2<uint64_t,8>(p8);
        reclaimArray(p8);
    }

    return 0;
}
