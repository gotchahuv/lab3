import subprocess
import time
import matplotlib.pyplot as plt
files = [
    "test_1000.txt",
    "test_3000.txt",
    "test_6000.txt",
    "test_10000.txt",
    "test_15000.txt",
    "test_20000.txt",
]
data=[open(name, encoding="utf-8").read() for name in files]
sizes=[len(row.split()) for row in data]
def measure(choice, numbers):
    start=time.perf_counter()
    subprocess.run(
        ["./lab3.exe"],
        input=f"{choice}\n{numbers}\n0\n",
        text=True,
        stdout=subprocess.DEVNULL,
        check=True,
    )
    return time.perf_counter()-start
insertion=[measure(1, row) for row in data]
merge=[measure(2, row) for row in data]
plt.plot(sizes, insertion, "o-", label="Прямое включение O(n^2)")
plt.plot(sizes, merge, "o-", label="Слияние O(n log n)")
plt.xlabel("Количество чисел")
plt.ylabel("Время, сек")
plt.grid()
plt.legend()
plt.savefig("graph.png")
plt.show()