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
    sorted_stack=None
    while top is not None:
        top, current=stack_pop(top)
        moved=0
        while sorted_stack is not None:
            sorted_stack, val=stack_pop(sorted_stack)
            if val<current:
                top=stack_push(top, val)
                moved+=1
            else:
                sorted_stack=stack_push(sorted_stack, val)
                break
        sorted_stack=stack_push(sorted_stack, current)
        while moved>0:
            top, val=stack_pop(top)
            sorted_stack=stack_push(sorted_stack, val)
            moved-=1
    return sorted_stack
def merge(left, right):
    temp=None
    l_val=r_val=None
    has_l=left is not None
    if has_l:
        left, l_val=stack_pop(left)
    has_r=right is not None
    if has_r:
        right, r_val=stack_pop(right)
    while has_l and has_r:
        if l_val<=r_val:
            temp=stack_push(temp, l_val)
            has_l=left is not None
            if has_l:
                left, l_val=stack_pop(left)
        else:
            temp=stack_push(temp, r_val)
            has_r=right is not None
            if has_r:
                right,r_val=stack_pop(right)
    while has_l:
        temp=stack_push(temp, l_val)
        has_l=left is not None
        if has_l:
            left, l_val=stack_pop(left)
    while has_r:
        temp=stack_push(temp, r_val)
        has_r=right is not None
        if has_r:
            right,r_val=stack_pop(right)
    result=None
    while temp is not None:
        temp,val=stack_pop(temp)
        result=stack_push(result, val)
    return result
def merge_sort(top):
    temp=None
    count=0
    while top is not None:
        top, val=stack_pop(top)
        temp=stack_push(temp, val)
        count+=1
    if count<=1:
        if temp is not None:
            temp,val=stack_pop(temp)
            top=stack_push(top, val)
        return top
    mid=count // 2
    left=None
    right=None
    for _ in range(mid):
        temp, val=stack_pop(temp)
        left=stack_push(left, val)
    while temp is not None:
        temp, val=stack_pop(temp)
        right=stack_push(right, val)
    left=merge_sort(left)
    right=merge_sort(right)
    return merge(left, right)
def measure(sort_func, numbers):
    top=list_to_stack(numbers)
    start=time.perf_counter()
    sort_func(top)
    return time.perf_counter()-start
files = ["array_500.txt","array_1000.txt","array_2000.txt","array_3000.txt","array_4000.txt","array_5000.txt",
]
datasets = [[int(x) for x in open(name, encoding="utf-8").read().split()] for name in files]
sizes=[len(arr) for arr in datasets]
insertion_times=[measure(insertion_sort, arr) for arr in datasets]
merge_times=[measure(merge_sort, arr) for arr in datasets]
plt.plot(sizes, insertion_times, "o-", label="Прямое включение O(n^2)")
plt.plot(sizes, merge_times, "o-", label="Слияние O(n log n)")
plt.xlabel("Количество чисел")
plt.ylabel("Время, сек")
plt.grid()
plt.legend()
plt.savefig("graph.png")
plt.show()