import pandas as pd
import matplotlib.pyplot as plt
import sys

if len(sys.argv)==1:
    filename = "init.csv"
else: filename = sys.argv[1]
print(filename)
filename_csv = filename
df = pd.read_csv(filename_csv)

x = df['dimention']
y1 = df['base']
y2 = df['SIMD']
y3 = df['cuda']
y4 = df['cuda_lite']

plt.figure(figsize=(20, 12))
plt.figtext(0.5, 0.95, filename.split('.')[0], ha="center", fontsize=14, weight="bold")


plt.subplot(6, 1, 1)
plt.plot(x, y1, label='base', color='blue', marker='o', markersize=4)
plt.xlabel('side size', fontsize=12)
plt.ylabel('base : mcs', fontsize=12)
plt.grid(True, linestyle='--', alpha=0.7)
plt.legend()

plt.subplot(6, 1, 2)
plt.plot(x, y2, label='SIMD', color='green', marker='s', markersize=4)
plt.xlabel('side size', fontsize=12)
plt.ylabel('SIMD : mcs', fontsize=12)
plt.grid(True, linestyle='--', alpha=0.7)
plt.legend()

plt.subplot(6, 1, 3)
plt.plot(x, y3, label='cuda', color='red', marker='^', markersize=4)
plt.xlabel('side size', fontsize=12)
plt.ylabel('cuda : mcs', fontsize=12)
plt.grid(True, linestyle='--', alpha=0.7)
plt.legend()

plt.subplot(6, 1, 4)
plt.plot(x, y4, label='cuda_lite', color='purple', marker='*', markersize=4)
plt.xlabel('side size', fontsize=12)
plt.ylabel('cuda_lite : mcs', fontsize=12)
plt.grid(True, linestyle='--', alpha=0.7)
plt.legend()

plt.subplot(6, 1, 5)
plt.plot(x, y1, label='base', color='blue', marker='o', markersize=4)
# plt.plot(x, y2, label='SIMD', color='green', marker='s', markersize=4)
plt.plot(x, y3, label='cuda', color='red', marker='^', markersize=4)
plt.plot(x, y4, label='cuda_lite', color='purple', marker='*', markersize=4)
plt.xlabel('side size', fontsize=12)
plt.ylabel('base/cuda : mcs', fontsize=12)
plt.grid(True, linestyle='--', alpha=0.7)
plt.legend()

plt.subplot(6, 1, 6)
plt.plot(x, y1, label='base', color='blue', marker='o', markersize=4)
plt.plot(x, y2, label='SIMD', color='green', marker='s', markersize=4)
plt.xlabel('side size', fontsize=12)
plt.ylabel('base/SIMD : mcs', fontsize=12)
plt.grid(True, linestyle='--', alpha=0.7)
plt.legend()

plt.tight_layout(pad=3.0)
plt.savefig(filename.split('.')[0]+'.png', dpi=200, bbox_inches='tight')
# plt.show()