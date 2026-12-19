import random
import statistics
import time
import matplotlib.pyplot as plt


class Node:
    def __init__(self, data, next_node=None):
        self.data = data
        self.next = next_node


def stack_push(top, value):
    return Node(value, top)


def stack_pop(top):
    if top is None:
        return None, None
    return top.next, top.data


def list_to_stack(numbers):
    top = None
    for x in numbers:
        top = stack_push(top, x)
    return top


def insertion_sort(top):
    sorted_stack = None
    while top is not None:
        top, current = stack_pop(top)
        moved = 0
        while sorted_stack is not None:
            sorted_stack, val = stack_pop(sorted_stack)
            if val < current:
                top = stack_push(top, val)
                moved += 1
            else:
                sorted_stack = stack_push(sorted_stack, val)
                break
        sorted_stack = stack_push(sorted_stack, current)
        while moved > 0:
            top, val = stack_pop(top)
            sorted_stack = stack_push(sorted_stack, val)
            moved -= 1
    return sorted_stack


def merge(left, right):
    temp = None
    l_val = r_val = None
    has_l = left is not None
    if has_l:
        left, l_val = stack_pop(left)
    has_r = right is not None
    if has_r:
        right, r_val = stack_pop(right)
    while has_l and has_r:
        if l_val <= r_val:
            temp = stack_push(temp, l_val)
            has_l = left is not None
            if has_l:
                left, l_val = stack_pop(left)
        else:
            temp = stack_push(temp, r_val)
            has_r = right is not None
            if has_r:
                right, r_val = stack_pop(right)
    while has_l:
        temp = stack_push(temp, l_val)
        has_l = left is not None
        if has_l:
            left, l_val = stack_pop(left)
    while has_r:
        temp = stack_push(temp, r_val)
        has_r = right is not None
        if has_r:
            right, r_val = stack_pop(right)
    result = None
    while temp is not None:
        temp, val = stack_pop(temp)
        result = stack_push(result, val)
    return result


def merge_sort(top):
    temp = None
    count = 0
    while top is not None:
        top, val = stack_pop(top)
        temp = stack_push(temp, val)
        count += 1
    if count <= 1:
        if temp is not None:
            temp, val = stack_pop(temp)
            top = stack_push(top, val)
        return top
    mid = count // 2
    left = None
    right = None
    for _ in range(mid):
        temp, val = stack_pop(temp)
        left = stack_push(left, val)
    while temp is not None:
        temp, val = stack_pop(temp)
        right = stack_push(right, val)
    left = merge_sort(left)
    right = merge_sort(right)
    return merge(left, right)


def measure(sort_func, numbers, repeats=1):
    times = []
    for _ in range(repeats):
        top = list_to_stack(numbers)
        start = time.perf_counter()
        sort_func(top)
        times.append(time.perf_counter() - start)
    return statistics.median(times)
files = ["array_500.txt","array_1000.txt","array_2000.txt","array_3000.txt","array_4000.txt","array_5000.txt",]
big_datasets = []
for name in files:
    with open(name, encoding="utf-8") as f:
        big_datasets.append([int(x) for x in f.read().split()])

big_sizes = [len(arr) for arr in big_datasets]
big_insertion_times = [measure(insertion_sort, arr) for arr in big_datasets]
big_merge_times = [measure(merge_sort, arr) for arr in big_datasets]
small_sizes = [5, 10, 15, 20, 30, 40, 50, 70, 100, 150, 200]
random.seed(42)
small_datasets = [[random.randint(-1000, 1000) for _ in range(n)] for n in small_sizes]
small_insertion_times = [measure(insertion_sort, arr, repeats=50) * 1000 for arr in small_datasets]
small_merge_times = [measure(merge_sort, arr, repeats=50) * 1000 for arr in small_datasets]
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

ax1.plot(big_sizes, big_insertion_times, "o-", label="Прямое включение O(n^2)")
ax1.plot(big_sizes, big_merge_times, "o-", label="Слияние O(n log n)")
ax1.set_title("Большие значения (500–5000)")
ax1.set_xlabel("Количество чисел")
ax1.set_ylabel("Время, сек")
ax1.grid(True)
ax1.legend()

ax2.plot(small_sizes, small_insertion_times, "o-", label="Прямое включение O(n^2)")
ax2.plot(small_sizes, small_merge_times, "o-", label="Слияние O(n log n)")
ax2.set_title("Малые значения (5–200)")
ax2.set_xlabel("Количество чисел")
ax2.set_ylabel("Время, мс")
ax2.grid(True)
ax2.legend()

plt.tight_layout()
plt.savefig("graph.png", dpi=150)
plt.show()