# Wolf Spectrum

A WCLAP port of [Wolf Spectrum](https://github.com/wolf-plugins/wolf-spectrum) by Patrick Desaulniers (GPL-3.0-or-later). It is not an
official build.

It is based on commit 06fde79 of 2026, not on the release v1.0.0 of 2019: that one's DPF has no web backend, and the repository of its
submodule `inih` is gone. The plugin still calls itself 1.0.0, its status bar says 1.1.0.

Build: `git submodule update --init dpf libs/kissfft libs/readerwriterqueue`, in `dpf` the same for `dgl/src/pugl-upstream`, then
`scripts/build-port.sh ../wolf-spectrum` in `circuit-forge`.

## How the sound gets to the page

The original's editor reads the plugin's queue directly. Here the two are separate modules, so the page asks for new samples once for each
picture, and the module's main thread answers with what the queue holds (`src/SampleTap.hpp`, `module.cpp`, `editor.cpp`). The audio
thread only puts samples into the lock-free queue, and only for two seconds after each question: without an open editor, or with one in
a background tab, nothing piles up. What is in the queue then, 0.4 s at 48 kHz at most, is shown first when the editor asks again.

The FFT runs in the page, as it runs in the original's editor. The window, the smoothing and the lines depend on the editor's frames and
block size, so the original's code stays as it is and gives the same picture. No FFT loads the audio thread or the module's main thread,
which web hosts often run on the audio thread. The price is 190 kB/s of messages at 48 kHz.

## What works

The picture was compared with the unchanged original's, run natively on a Mac with the same samples in the same steps: sweep, noise, silence
and sines, all block sizes, both scalings, the three channel mixes, gain, 44.1 to 192 kHz, after resizing and with the mouse held, in
Chromium, WebKit and Firefox at density 1, 1.5 and 2. No pixel differs by more than 2 of 255, except where a position isn't a whole number
of pixels at density 1.5.

The output, and the samples that reach the page, are identical to the bit to the original's.

Tried by script in all three: values from the host, a state loaded and the editor reopened, also with the audio suspended, five sample
rates, four instances at once, a background tab (simulated), the frequency under the mouse, `` ` `` to clear, the resize handle.

## What doesn't

- In a window higher than 2048 physical pixels, a part of the picture stands still: the original's texture has 2048 lines.

- On a busy computer the page can draw fewer than 60 pictures a second, in Firefox with four editors open down to about 15. It then scrolls
  slower. When it gets so slow that the queue is full before the next question (0.4 s at 48 kHz, 0.1 s at 192 kHz), parts of the sound
  are missing in the picture. It goes on with the current sound, however long the gap was.

As in the original:

- The editor has no controls. All parameters are set by the host.
- The captions don't grow with the density of the screen: at 200 % they are half as large.
- When the host stops the audio, the last spectrum goes on scrolling.

Not tested: the page in a native host, touch, a real screen with 120 pictures a second.

## What was changed

- `SampleTap.hpp` is new. `DISTRHO_PLUGIN_WANT_DIRECT_ACCESS` can be set to 0 from outside, then plugin and spectrogram use it.
- `ScrollingTexture`: only new lines are uploaded, not 16 MB for each picture. The buffers have the size they need instead of four times
  that. Lines beyond the texture are left out; the original wrote past its end.
- `Ringbuffer` no longer counts all samples in an `int`: after about 12 hours at 48 kHz the original writes in front of its memory.
- The smallest size of 1024x200 follows the browser's zoom. DPF keeps it in physical pixels, so below 100 % the editor was cut off.
- The page draws at most 60 pictures a second. The spectrogram moves two lines with each, so it would run twice as fast on a 120 Hz screen.

New are this folder, the workflow, and a line in the README. The original's workflow is gone.
