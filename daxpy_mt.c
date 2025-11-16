// daxpy_mt.c - Multi-threaded DAXPY using pthreads
// y = a * x + y
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    double *x;
    double *y;
    double a;
    size_t start;
    size_t end;
    int tid;
} daxpy_args_t;

void *daxpy_worker(void *arg) {
    daxpy_args_t *args = (daxpy_args_t *)arg;
    for (size_t i = args->start; i < args->end; ++i) {
        args->y[i] = args->a * args->x[i] + args->y[i];
    }
    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <vector_size> <num_threads> <scalar_a>\n", argv[0]);
        return 1;
    }

    size_t n = (size_t)atol(argv[1]);
    int num_threads = atoi(argv[2]);
    double a = atof(argv[3]);

    double *x = (double *)malloc(n * sizeof(double));
    double *y = (double *)malloc(n * sizeof(double));
    if (!x || !y) {
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }

    for (size_t i = 0; i < n; ++i) {
        x[i] = 1.0;
        y[i] = 2.0;
    }

    pthread_t *threads = (pthread_t *)malloc(num_threads * sizeof(pthread_t));
    daxpy_args_t *targs = (daxpy_args_t *)malloc(num_threads * sizeof(daxpy_args_t));

    size_t chunk = n / num_threads;
    for (int t = 0; t < num_threads; ++t) {
        size_t start = t * chunk;
        size_t end = (t == num_threads - 1) ? n : start + chunk;
        targs[t].x = x;
        targs[t].y = y;
        targs[t].a = a;
        targs[t].start = start;
        targs[t].end = end;
        targs[t].tid = t;
        pthread_create(&threads[t], NULL, daxpy_worker, &targs[t]);
    }

    for (int t = 0; t < num_threads; ++t) {
        pthread_join(threads[t], NULL);
    }

    // Simple checksum to prevent dead code elimination
    double checksum = 0.0;
    for (size_t i = 0; i < n; ++i) {
        checksum += y[i];
    }
    printf("Checksum: %.4f\n", checksum);

    free(x);
    free(y);
    free(threads);
    free(targs);

    return 0;
}
