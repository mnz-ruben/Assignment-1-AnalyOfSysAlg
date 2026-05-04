# CMPS 400 Assignment 1 Written Answers

## Problem 2: Determine the Order of Growth

1. `for (int i = 0; i < 15; i++) { sum += i; }`

   **Time Complexity: O(1)**

   This loop always runs 15 times, no matter how large the input size is. Since the number of steps does not grow with n, it is constant time.

2. `for (int i = 0; i < n; i++) { sum += a[i]; }`

   **Time Complexity: O(n)**

   This loop runs once for each element in the array. If n gets bigger, the number of operations grows at the same rate.

3. 
   `for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            count++;
        }
    }`

   **Time Complexity: O(n^2)**

   The outer loop runs n times, and for each outer loop run, the inner loop also runs n times. This creates n * n total operations.

4.
   `int i = 1;
    while (i < n) {
        i *= 2;
    }`

   **Time Complexity: O(log n)**

   The value of i doubles every time the loop runs. Since the loop cuts down the number of needed steps by growing quickly, it has logarithmic time complexity.

5.
   `int i = 2;
    while (i <= n) {
        i = i * i;
    }`

   **Time Complexity: O(log log n)**

   The value of i grows extremely fast because it is squared each time. Since it reaches n much faster than doubling, the growth is O(log log n).

## Problem 3: Short Answer Questions

1. **Why is asymptotic analysis usually more useful than timing two programs on a single computer?**

   Asymptotic analysis is more useful because it focuses on how an algorithm grows as input size increases. Timing two programs on one computer can be affected by hardware, operating system activity, compiler differences, and other outside factors.

2. **Why does Binary Search require sorted data?**

   Binary Search requires sorted data because it compares the target to the middle value and then decides which half of the data to ignore. If the data is not sorted, the algorithm cannot know which side the target might be on.

3. **For a nearly sorted array, which algorithm is usually a better choice: Selection Sort or Insertion Sort? Explain.**

   Insertion Sort is usually better for a nearly sorted array because it does less work when most elements are already close to their correct position. It only shifts elements when needed, while Selection Sort still scans the rest of the array every time.

4. **If memory writes are expensive, which algorithm is usually more attractive: Selection Sort or Insertion Sort? Explain.**

   Selection Sort is usually more attractive when memory writes are expensive because it performs fewer swaps. Insertion Sort may shift many elements, which can create more memory writes.
