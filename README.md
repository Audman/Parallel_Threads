# Task 1

```sh
~/.../HW/2$ ./task1
```

```
T1 running (pthread ID: 124921151747776)
T2 running (pthread ID: 124921143355072)
T3 running (pthread ID: 124921134962368)
```

# Task 2
```sh
~/.../HW/2$ ./task2
```

```
Sequential sum:  2475133561
Sequential time: 0.083234 seconds

Parallel sum:  2475133561
Parallel time: 0.023423 seconds
```

# Task 3
```sh
~/.../HW/2$ ./task3
```

```
Sequential sum:  2147483646
Sequential time: 0.053158 seconds

Parallel sum:  2147483646
Parallel time: 0.022416 seconds
```

# Task 4

Up to 50M:

```sh
~/.../HW/2$ ./task4
```

```
Sequential prime count: 3001134
Sequential time: 44.952580 seconds

Parallel prime count: 3001134
Parallel time: 15.250699 seconds

Better Sequental prime count: 3001134
Better Sequental Time: 13.121584 seconds
```

# Task 5
```sh
~/.../HW/2$ taskset -c 0,1 ./task5
```

```
Main thread (PID 952880) running on CPU 0
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 0)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 0)
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 500000000)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 500000000)
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 1000000000)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 1000000000)
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 1500000000)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 1500000000)
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 2000000000)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 2000000000)
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 2500000000)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 2500000000)
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 3000000000)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 3000000000)
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 3500000000)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 3500000000)
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 4000000000)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 4000000000)
Thread 0 (pthread ID 126284533331648) on CPU 1 (iteration 4500000000)
Thread 1 (pthread ID 126284524938944) on CPU 0 (iteration 4500000000)
Thread 0 finished on CPU 1
Thread 1 finished on CPU 0
All threads completed.
```

```sh
~/.../HW/2$ ./task5
```

```
Main thread (PID 952984) running on CPU 6
Thread 0 (pthread ID 137577665394368) on CPU 4 (iteration 0)
Thread 1 (pthread ID 137577657001664) on CPU 2 (iteration 0)
Thread 1 (pthread ID 137577657001664) on CPU 6 (iteration 500000000)
Thread 0 (pthread ID 137577665394368) on CPU 4 (iteration 500000000)
Thread 1 (pthread ID 137577657001664) on CPU 6 (iteration 1000000000)
Thread 0 (pthread ID 137577665394368) on CPU 4 (iteration 1000000000)
Thread 1 (pthread ID 137577657001664) on CPU 6 (iteration 1500000000)
Thread 0 (pthread ID 137577665394368) on CPU 4 (iteration 1500000000)
Thread 1 (pthread ID 137577657001664) on CPU 6 (iteration 2000000000)
Thread 0 (pthread ID 137577665394368) on CPU 5 (iteration 2000000000)
Thread 1 (pthread ID 137577657001664) on CPU 11 (iteration 2500000000)
Thread 0 (pthread ID 137577665394368) on CPU 5 (iteration 2500000000)
Thread 0 (pthread ID 137577665394368) on CPU 5 (iteration 3000000000)
Thread 1 (pthread ID 137577657001664) on CPU 11 (iteration 3000000000)
Thread 1 (pthread ID 137577657001664) on CPU 11 (iteration 3500000000)
Thread 0 (pthread ID 137577665394368) on CPU 5 (iteration 3500000000)
Thread 1 (pthread ID 137577657001664) on CPU 11 (iteration 4000000000)
Thread 0 (pthread ID 137577665394368) on CPU 5 (iteration 4000000000)
Thread 1 (pthread ID 137577657001664) on CPU 11 (iteration 4500000000)
Thread 0 (pthread ID 137577665394368) on CPU 5 (iteration 4500000000)
Thread 1 finished on CPU 11
Thread 0 finished on CPU 5
All threads completed.
```
