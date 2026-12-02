# Analog Front-End and ADC Noise Characterization

Collects 1024 twelve-bit samples at a nominal 1 kS/s and reports mean, RMS noise about the block mean, minimum, maximum and rail hits. RMS noise is reported in ADC counts. A block that misses an entire sample period is marked invalid.

Install PlatformIO Core, plug in the Nucleo ST-LINK USB port and run these commands from this repository.

```sh
pio run
pio run -t upload
pio device monitor
```

Connect A0 to the midpoint of a divider made from two 2.2 kΩ resistors between the board's 3V3 and GND. Put a 100 nF ceramic capacitor across the lower resistor for the filtered run. The nominal RC corner is about 1.45 kHz. Compare several blocks with the capacitor fitted and removed, keeping the USB supply, wiring, sample rate and input level fixed. The board's supply and ADC reference are part of this measurement.

Send the lowercase letter `r` over serial to dump the next completed raw block. Save serial output as `capture.txt`, then create a histogram in CSV format.

```sh
python tools/histogram.py capture.txt > histogram.csv
```

Use `--block 3` to select a specific raw block. Check the summary for its validity and rail-hit count. Convert RMS counts to millivolts using your measured ADC reference divided by 4095. The result measures input-referred noise under the stated setup. It is a DC noise test.

