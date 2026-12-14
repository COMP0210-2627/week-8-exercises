import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
import sys

file = sys.argv[1]
data = np.loadtxt(file)

times = data[:, 0]
coords = data[:, 1:]

nframes = len(times)
nparticles = coords.shape[1] // 2

positions = coords.reshape(nframes, nparticles, 2)

xmin = -100 
xmax = 200 

ymin = -100
ymax = 200

size = max(xmax - xmin, ymax - ymin)
pad = 0.05 * size

fig, ax = plt.subplots(figsize=(8, 8))

ax.set_xlim(xmin - pad, xmax + pad)
ax.set_ylim(ymin - pad, ymax + pad)
ax.set_aspect("equal")

ax.set_xlabel("x")
ax.set_ylabel("y")

scatter = ax.scatter([], [], s=50)

# One trajectory line per particle
lines = []

for _ in range(nparticles):
    line, = ax.plot([], [], lw=1.5)
    lines.append(line)

title = ax.set_title("")

# Animation
def update(frame):

    current = positions[frame]

    scatter.set_offsets(current)

    for p in range(nparticles):
        trail = 10
        start = max(0, frame-trail)
        lines[p].set_data(
            positions[start:frame + 1, p, 0],
            positions[start:frame + 1, p, 1]
        )

    title.set_text(f"Step = {int(times[frame])}")

    return [scatter, title, *lines]

anim = FuncAnimation(
    fig,
    update,
    frames=nframes,
    interval=5,
    blit=True,
    repeat=False
)

plt.show()