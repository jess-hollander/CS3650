/** 
 * Threaded Merge Sort
 *
 * Multi-threaded version of msort.c. The number of threads comes from the
 * MSORT_THREADS environment variable (default 1). The array is split in half
 * recursively, handing one half to a new thread at each level, until the
 * thread budget runs out; from there each thread finishes its slice with the
 * regular single-threaded merge sort.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <errno.h>
#include <pthread.h>

#include <assert.h>

#include "timing.h"

#define tty_printf(...) (isatty(1) && isatty(0) ? printf(__VA_ARGS__) : 0)

#ifndef SHUSH
#define log(...) (fprintf(stderr, __VA_ARGS__))
#else 
#define log(...)
#endif

/*
 * arguments for a thread that sorts one slice of the array
 * nums and target are shared with the parent thread, but each thread only
 * touches indices in [from, to), so the slices never overlap
 * threads is how many threads (including this one) the slice may use
 */
typedef struct {
  long *nums;
  int from;
  int to;
  long *target;
  int threads;
} sort_args_t;

/**
 * Print the given array of longs, an element per line.
 */
void print_long_array(const long *array, int count) {
  for (int i = 0; i < count; ++i) {
    printf("%ld\n", array[i]);
  }
}

/**
 * Merge two slices of nums into the corresponding portion of target.
 */
void merge(long nums[], int from, int mid, int to, long target[]) {
  int left = from;
  int right = mid;

  int i = from;
  for (; i < to && left < mid && right < to; i++) {
    if (nums[left] <= nums[right]) {
      target[i] = nums[left];
      left++;
    }
    else {
      target[i] = nums[right];
      right++;
    }
  }
  if (left < mid) {
    memmove(&target[i], &nums[left], (mid - left) * sizeof(long));
  }
  else if (right < to) {
    memmove(&target[i], &nums[right], (to - right) * sizeof(long));
  }

}


/**
 * Sort the given slice of nums into target.
 *
 * Warning: nums gets overwritten.
 */
void merge_sort_aux(long nums[], int from, int to, long target[]) {
  if (to - from <= 1) {
    return;
  }

  int mid = (from + to) / 2;
  merge_sort_aux(target, from, mid, nums);
  merge_sort_aux(target, mid, to, nums);
  merge(nums, from, mid, to, target);
}


void threaded_merge_sort_aux(long nums[], int from, int to, long target[],
                             int threads);

/*
 * thread entry point, unpacks the args and sorts that slice
 * arg must point to a sort_args_t that stays alive until the thread is joined
 * always returns NULL
 */
void *sort_thread(void *arg) {
  sort_args_t *args = (sort_args_t *) arg;
  threaded_merge_sort_aux(args->nums, args->from, args->to, args->target,
                          args->threads);
  return NULL;
}

/*
 * same as merge_sort_aux, but uses up to `threads` threads total
 * (counting the calling thread)
 * when there's more than one thread available, the left half goes to a new
 * thread with half of the budget and the calling thread keeps the rest for
 * the right half. every split makes exactly one new thread, so a budget of T
 * ends up creating T - 1 new threads
 * assumes threads >= 1
 *
 * Warning: nums gets overwritten.
 */
void threaded_merge_sort_aux(long nums[], int from, int to, long target[],
                             int threads) {
  assert(threads >= 1);

  if (to - from <= 1) {
    return;
  }

  if (threads == 1) {
    merge_sort_aux(nums, from, to, target);
    return;
  }

  int mid = (from + to) / 2;
  int left_threads = threads / 2;
  int right_threads = threads - left_threads;

  // args live on this stack frame, which is fine since we join below
  // before returning
  sort_args_t left = { target, from, mid, nums, left_threads };
  pthread_t left_thread;
  if (pthread_create(&left_thread, NULL, sort_thread, &left) != 0) {
    perror("pthread_create");
    exit(1);
  }

  threaded_merge_sort_aux(target, mid, to, nums, right_threads);

  // both halves have to be done before they can be merged
  pthread_join(left_thread, NULL);
  merge(nums, from, mid, to, target);
}

/**
 * Sort the given array and return the sorted version, using at most
 * `threads` threads (including the caller). Assumes threads >= 1.
 *
 * The result is malloc'd so it is the caller's responsibility to free it.
 *
 * Warning: The source array gets overwritten.
 */
long *merge_sort(long nums[], int count, int threads) {
  long *result = calloc(count, sizeof(long));
  assert(result != NULL);

  memmove(result, nums, count * sizeof(long));

  threaded_merge_sort_aux(nums, 0, count, result, threads);

  return result;
}

/**
 * Based on command line arguments, allocate and populate an input and a 
 * helper array.
 *
 * Returns the number of elements in the array.
 */
int allocate_load_array(int argc, char **argv, long **array) {
  const char *path = argc > 1 ? argv[1] : "-";

  FILE *input = NULL;
  if (strcmp(path, "-") == 0) 
    input = stdin;
  else
    input = fopen(path, "r");

  if (input == NULL) {
    fprintf(stderr, "Error opening file %s: %s\n", path, strerror(errno));
    exit(1);
  }

  size_t count;
  assert(1 == fscanf(input, "%zu", &count));

  *array = calloc(count, sizeof(long));
  assert(*array != NULL);

  long element;
  size_t i = 0;
  while (i < count && fscanf(input, "%ld", &element) != EOF)  {
    (*array)[i++] = element;
  }

  log("Read %zu items\n", i);

  return count;
}

int main(int argc, char **argv) {
  stopwatch_t timer;

  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    fprintf(
        stderr, 
        "Usage: %s <filename>\n\n"
        "The first line of the file should be a count followed by that many lines containing\n"
        "a single decimal integer.\n",
        argv[0]);
    return 1;
  }


  // get the number of threads from the environment variable MSORT_THREADS
  // anything missing or less than 1 just means single threaded
  int thread_count = 1;
  if (getenv("MSORT_THREADS") != NULL)
    thread_count = atoi(getenv("MSORT_THREADS"));
  if (thread_count < 1)
    thread_count = 1;

  log("Running with %d thread(s). Reading input.\n", thread_count);

  // Read the input
  start_timer(&timer);
  long *array = NULL;
  int count = allocate_load_array(argc, argv, &array);
  stop_timer(&timer);

  log("Array read in %f seconds, beginning sort.\n", 
      time_in_secs(&timer));
 
  // Sort the array
  start_timer(&timer);
  long *result = merge_sort(array, count, thread_count);
  stop_timer(&timer);
  
  log("Sorting completed in %f seconds.\n", time_in_secs(&timer));

  // Print the result
  start_timer(&timer);
  print_long_array(result, count);
  stop_timer(&timer);
  
  log("Array printed in %f seconds.\n", time_in_secs(&timer));

  free(array);
  free(result);

  return 0;
}
