#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

void RandomDataInitialization(double* pArray, int Size) {
    srand((unsigned)time(NULL));
    for (int i = 0; i < Size; i++) {
        pArray[i] = (rand() / double(RAND_MAX)) * 2000.0 - 1000.0;
    }
}

void ProcessInitialization(double*& pArray, int& Size) {
    do {
        printf("\nEnter the size of the array: ");
        scanf("%d", &Size);
        if (Size <= 0)
            printf("Size must be greater than 0!\n");
    } while (Size <= 0);
    pArray = new double[Size];
    RandomDataInitialization(pArray, Size);
}

void ParallelResultCalculation(double* pArray, int Size,
    double& GlobalMin, double& GlobalMax) {
    GlobalMin = pArray[0];
    GlobalMax = pArray[0];

#pragma omp parallel
    {
        double LocalMin = pArray[0];
        double LocalMax = pArray[0];

#pragma omp for
        for (int i = 1; i < Size; i++) {
            if (pArray[i] < LocalMin) LocalMin = pArray[i];
            if (pArray[i] > LocalMax) LocalMax = pArray[i];
        }

#pragma omp critical
        {
            if (LocalMin < GlobalMin) GlobalMin = LocalMin;
            if (LocalMax > GlobalMax) GlobalMax = LocalMax;
        }
    }
}

void TestResult(double* pArray, int Size, double GlobalMin, double GlobalMax) {
    double SerialMin = pArray[0];
    double SerialMax = pArray[0];
    for (int i = 1; i < Size; i++) {
        if (pArray[i] < SerialMin) SerialMin = pArray[i];
        if (pArray[i] > SerialMax) SerialMax = pArray[i];
    }
    if (SerialMin == GlobalMin && SerialMax == GlobalMax)
        printf("\nResults of serial and parallel algorithms are IDENTICAL.\n");
    else
        printf("\nResults are NOT identical! Check the code.\n");
}

void ProcessTermination(double* pArray) {
    delete[] pArray;
}

int main() {
    double* pArray = NULL;
    int Size;
    double GlobalMin, GlobalMax;
    double Start, Finish, Duration;
    int NumThreads;

    printf("Parallel min/max search program (OpenMP)\n");

    ProcessInitialization(pArray, Size);

    printf("Enter the number of threads: ");
    scanf("%d", &NumThreads);
    omp_set_num_threads(NumThreads);

    Start = omp_get_wtime();
    ParallelResultCalculation(pArray, Size, GlobalMin, GlobalMax);
    Finish = omp_get_wtime();
    Duration = Finish - Start;

    TestResult(pArray, Size, GlobalMin, GlobalMax);

    printf("Array size       : %d\n", Size);
    printf("Minimum value    : %.6f\n", GlobalMin);
    printf("Maximum value    : %.6f\n", GlobalMax);
    printf("Number of threads: %d\n", NumThreads);
    printf("Time of execution: %.6f sec\n", Duration);

    ProcessTermination(pArray);
    return 0;
}