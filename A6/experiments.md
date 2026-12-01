# Threaded Merge Sort Experiments


## Host 1: Personal laptop (Windows 11, MSYS2)

- CPU: AMD Ryzen AI Max+ 388 w/ Radeon 8060S
- Cores: 8 physical cores, 16 logical processors (SMT), `nproc` reports 16
- Cache size (if known): 8 MB L2, 32 MB L3
- RAM: 28 GB (usable, as reported by Windows)
- Storage (if known): 512 GB KIOXIA NVMe SSD (~270 GB free during the tests)
- OS: Windows 11 Home, code compiled natively with MSYS2 gcc 16.2.0 (UCRT64), using winpthreads for the pthread library

### Input data

I generated 50,000,000 random numbers between 1 and 50,000,000 with the provided script:

```
./numbers 1 50000000 > fifty-million.txt
```

The file is ~450 MB, so I kept it out of the repo. Running the single-threaded `msort` on it gave "Sorting completed in 12.272919 seconds." Reading the input takes another ~10 s and printing takes ~23 s, but those are not part of the times below.

Number of processes: `ps aux | wc -l` under MSYS2 only lists MSYS processes, so I counted the Windows processes with `tasklist` before each thread count. It stayed between 364 and 374 for the whole run (exact numbers are listed with each set below). I had VS Code open, but nothing else heavy was running.

### Experiments

All runs were done back to back with the same input file. Output went to `/dev/null` so only the timing lines on stderr were shown.

#### 1 Thread

Processes before starting: 364

Command used to run experiment: `MSORT_THREADS=1 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 9.104210 seconds
2. 8.610523 seconds
3. 13.463582 seconds
4. 11.709854 seconds

Average: 10.72 s

#### 2 Threads

Processes before starting: 367

Command used to run experiment: `MSORT_THREADS=2 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 6.488515 seconds
2. 7.063454 seconds
3. 7.053837 seconds
4. 7.054617 seconds

Average: 6.92 s

#### 4 Threads

Processes before starting: 369

Command used to run experiment: `MSORT_THREADS=4 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 4.404763 seconds
2. 4.329271 seconds
3. 4.797715 seconds
4. 5.040205 seconds

Average: 4.64 s

#### 8 Threads (number of physical cores)

Processes before starting: 373

Command used to run experiment: `MSORT_THREADS=8 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 3.106976 seconds
2. 3.364560 seconds
3. 3.392034 seconds
4. 3.341903 seconds

Average: 3.30 s

#### 16 Threads (number of logical processors)

Processes before starting: 374

Command used to run experiment: `MSORT_THREADS=16 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 2.717580 seconds
2. 2.667085 seconds
3. 2.691455 seconds
4. 2.689537 seconds

Average: 2.69 s

#### 32 Threads

Processes before starting: 369

Command used to run experiment: `MSORT_THREADS=32 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 2.691187 seconds
2. 2.672044 seconds
3. 2.732917 seconds
4. 2.668682 seconds

Average: 2.69 s

#### 64 Threads

Processes before starting: 366

Command used to run experiment: `MSORT_THREADS=64 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 2.664508 seconds
2. 2.657960 seconds
3. 2.620107 seconds
4. 2.660080 seconds

Average: 2.65 s

### Summary

| Threads | Avg sort time (s) | Speedup vs. 1 thread |
|--------:|------------------:|---------------------:|
| 1       | 10.72             | 1.00x                |
| 2       | 6.92              | 1.55x                |
| 4       | 4.64              | 2.31x                |
| 8       | 3.30              | 3.25x                |
| 16      | 2.69              | 3.99x                |
| 32      | 2.69              | 3.99x                |
| 64      | 2.65              | 4.05x                |


## Host 2: Khoury Login (login-students)

- CPU: Intel Xeon Silver 4214R @ 2.40GHz
- Cores: `nproc` and `lscpu` report 24 CPUs (24 cores per socket, 1 socket). Intel lists the 4214R as 12 cores / 24 threads, so this is probably a VM exposing all 24 hardware threads as cores.
- Cache size (if known): 32 KB L1d, 32 KB L1i, 1 MB L2, 16.5 MB L3
- RAM: 156 GB
- Storage (if known): home directory is on a 3.0 TB NFS share (79% used)
- OS: Rocky Linux 8.10 (Green Obsidian), gcc with the provided Makefile

### Input data

Same as Host 1: 50,000,000 random numbers made with `./numbers 1 50000000 > fifty-million.txt`, generated directly on the server. `msort` took 12.223728 seconds to sort it.

Number of processes (`ps aux | wc -l`) was between 1060 and 1086 during the experiments. This is a shared server, so most of those belong to other users, and I couldn't control what else was running.

### Experiments

#### 1 Thread

Processes before starting: 1084

Command used to run experiment: `MSORT_THREADS=1 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 12.877801 seconds
2. 12.946359 seconds
3. 13.131966 seconds
4. 12.838665 seconds

Average: 12.95 s

#### 2 Threads

Processes before starting: 1086

Command used to run experiment: `MSORT_THREADS=2 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 6.837414 seconds
2. 6.833985 seconds
3. 6.681844 seconds
4. 6.761399 seconds

Average: 6.78 s

#### 12 Threads (half of nproc, physical core count of the 4214R)

Processes before starting: 1085

Command used to run experiment: `MSORT_THREADS=12 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 2.423357 seconds
2. 2.474889 seconds
3. 2.418146 seconds
4. 2.440015 seconds

Average: 2.44 s

#### 24 Threads (nproc)

Processes before starting: 1084

Command used to run experiment: `MSORT_THREADS=24 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 1.885513 seconds
2. 1.868990 seconds
3. 1.927643 seconds
4. 1.918177 seconds

Average: 1.90 s

#### 48 Threads

Processes before starting: 1070

Command used to run experiment: `MSORT_THREADS=48 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 1.729927 seconds
2. 1.765479 seconds
3. 1.665485 seconds
4. 1.748438 seconds

Average: 1.73 s

#### 96 Threads

Processes before starting: 1060

Command used to run experiment: `MSORT_THREADS=96 ./tmsort fifty-million.txt > /dev/null`

Sorting portion timings:

1. 1.644340 seconds
2. 1.632220 seconds
3. 1.658292 seconds
4. 1.661711 seconds

Average: 1.65 s

### Summary

| Threads | Avg sort time (s) | Speedup vs. 1 thread |
|--------:|------------------:|---------------------:|
| 1       | 12.95             | 1.00x                |
| 2       | 6.78              | 1.91x                |
| 12      | 2.44              | 5.31x                |
| 24      | 1.90              | 6.82x                |
| 48      | 1.73              | 7.49x                |
| 96      | 1.65              | 7.85x                |


## Observations and Conclusions

On Host 1 the sort time kept going down up to 16 threads. After that, adding threads made basically no difference: 16, 32 and 64 threads were all within about 0.05 s of each other. 16 is the number of logical processors on this laptop (8 physical cores with 2 hardware threads each), so performance stops improving once there's one thread per logical processor. Past that, the extra threads just take turns on the same hardware, so they don't add any real parallel work. They also didn't make things noticeably slower, probably because my implementation only creates `T - 1` threads up front and each one does a big chunk of work, so the extra context switching is small compared to the sort itself.

The jump from 8 to 16 threads (3.30 s to 2.69 s, about 20% faster) is smaller than the jump from 4 to 8. That makes sense, because the second hardware thread on a core shares that core's execution units and cache with the first one. So it helps a bit, but it's not like getting 8 more real cores.

The speedup is also well below linear (about 4x with 16 threads, not 16x). A few reasons I think this happens:

- The merges near the top of the recursion are done by one thread. The very last merge walks all 50 million elements on a single thread no matter how many threads there are, and the level below it only uses 2 threads, and so on. That part doesn't get faster with more threads.
- Merge sort is mostly memory bound: it copies a lot of data between the two arrays and doesn't do much computation per element. Once several cores are all streaming through ~800 MB of arrays, they end up competing for memory bandwidth.
- Thread creation and joining add some overhead, though it's small here since there are only 15 extra threads at most.

The 1-thread times also varied a lot more than the others (8.6 s to 13.5 s). I think this is just Windows background activity and the CPU changing its clock speed (boost and power management on a laptop) more than anything about the program. The multithreaded runs were much more consistent.

On Host 2 (Khoury Login) the big improvements kept going up to 24 threads, which is what `nproc` reports. Going from 24 to 48 threads only helped by about 9%, and 48 to 96 by about 5%, so 24 is about where adding threads stops being significant. That matches the number of logical CPUs again, same as on Host 1. The small gains past 24 are probably because Khoury Login is shared with ~1000 other processes. With more threads, my program gets a bigger share of the CPU time compared to everyone else, so it keeps speeding up a little even though there aren't any more cores.

Comparing the two machines:

- The laptop is faster per core. With 1 thread it sorted in 10.72 s vs. 12.95 s on the Xeon, which makes sense since the laptop CPU is newer and boosts to a higher clock than the 2.4 GHz Xeon.
- Khoury scales better because it has more CPUs. 2 threads gave almost exactly 2x there (1.91x) compared to 1.55x on the laptop, and the best time was 1.65 s vs. 2.65 s. The best speedup was about 7.9x vs. about 4x.
- On both machines, the point where more threads stop helping is the number of logical CPUs (16 on the laptop, 24 on Khoury). Using more threads than that never made the sort slower, but it didn't really make it faster either.

I also ran `make valgrind` on Khoury, and both `msort` and `tmsort` reported 0 bytes definitely or indirectly lost and 0 errors. Since that runs `tmsort` with 1 thread by default, I also ran `MSORT_THREADS=8 make valgrind-tmsort` to check the threaded path, and it was also 0 bytes lost with 0 errors.
