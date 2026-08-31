/*
!!!~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~!!!
!!! Copyright (c) 2017-20, Lawrence Livermore National Security, LLC
!!! and DataRaceBench project contributors. See the DataRaceBench/COPYRIGHT file for details.
!!!
!!! SPDX-License-Identifier: (BSD-3-Clause)
!!!~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~!!!
*/

/* This kernel imitates the nature of a program from the NAS Parallel Benchmarks 3.0 MG suit.
 * Use of private clause at 26:28 will ensure that there is no data race. No Data Race Pairs.
 */


// #include <stdio.h>
// #include <omp.h>

extern unsigned int __THREADS;
#define DIM_SIZE 32
#define SECTION_SIZE DIM_SIZE / __THREADS

// omp parallel by default shares "a[][][]" and "m"
double a[DIM_SIZE][DIM_SIZE][DIM_SIZE];
int m = 3;

void thread_start(void *data) {
    int j,k,m;
    double tmp1;

    int id    = (int) data;
    int start = id * SECTION_SIZE;
    int end   = start + SECTION_SIZE;

    for (int i = start; i < end; i++) {
        for (j = 0; j < DIM_SIZE; j++) {
            for (k = 0; k < DIM_SIZE; k++) {
                tmp1 = 6.0 / m;
                a[i][j][k] = tmp1+4;
            }
        }
    }

    // By default, "i" is private per thread. "m" and "a" are shared
    /* Original */
    /*

  int i,j,k,m;
  double tmp1;

  double a[DIM_SIZE][DIM_SIZE][DIM_SIZE];


  #pragma omp parallel for private(j,k,tmp1)
  for (i = 0; i < 32; i++) {
    for (j = 0; j < 32; j++) {
      for (k = 0; k < 32; k++) {
        tmp1 = 6.0/m;
        a[i][j][k] = tmp1+4;
      }
    }
  }

    */
}

int main(){

  for (unsigned long i = 0; i < __THREADS; ++i) {
      skd_add_thread(&thread_start, (void*)i);
  }
  skd_run();

  return 0;
}
