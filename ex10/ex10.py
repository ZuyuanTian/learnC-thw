import sys

# sys.argv[0] 通常是脚本名称，所以从 1 开始
for i in range(1, len(sys.argv)):
    print(f"arg {i}: {sys.argv[i]}")

states = ["California", "Oregon", "Washington", "Texas"]

for i, state in enumerate(states):
    print(f"state {i}: {state}")
