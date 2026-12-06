# Arduino Nano VFD

![Full System](Images/Full%20System.jpg)

## Overview

This is a hardware \& software project to utilize various Vacuum Fluorescent Displays (VFD) in art projects driven from an Arduino Nano system. Most of the displays are sourced from recycled consumer electronics. In almost all volume consumer products the displays themselves were customized for each product, necessitating both the hardware \& software being flexible enough to efficiently accommodate each displays uniqueness.

For example, these are a Philips FC-40, Sony CDP-C305, Panasonic DVD-RV32,
Sony DVP-NS725P and Kenwood KR-V77R

![Various VFDs](Images/Multi-VFD%20System%20CTR20260701.jpg)

## Hardware

VFD are somewhat awkward to use. They need a low voltage high current biased filament supply (a few volts and a few hundred milliamps) and a high voltage drive supply for the digit elements (around 20 to 40 volts). Thankfully they were so prevalent several driver ICs were manufactured that included basic serial shift registers, bit map integrated stand alone driver ICs, alphanumeric controllers and microcontrollers with integrated VFD support. In almost all cases, the communications with these driver ICs is by 2-wire serial that the Arduino SPI port can drive efficiently.

### Universal VFD V1.20 PCB

This PCB is designed for raw serial shift register drive using up to three SN75518 (or equivalent, there are several) ICs. The design has support to allow
two separate VFDs to be mounted on the same PCB for efficiency.

![Universal VFD V1.20 PCB](Images/Universal%20VFD%20V1.20%20PCB.jpg)

Features:

* 210mm maximum total display width
* 96-anode 2mm pitch VFD connector
* 80-anode 0.1" pitch VFD connector
* 3-row patch area to facilitate rewiring
* Four 1W filament voltage tuning resistors

In prior projects I've used OSHPark and earlier versions of this project used
JLCPCB for PCB manufacturing. The latest V1.20 revision used [PCBWay](https://www.pcbway.com/). The quality was excellent - for example the board outline
was smoothly finished (compared to JLCPCB that was more rough cut).
The PCBWay plot review also automatically compensated for an alignment
error in the plot output such that the resulting PCBs were still good!

### Universal VFD V1.20.128 PCB

This is a pure AI generated PCB derived from the V1.20 version that extends
the length to up to four SN75518 ICs with up to 128 anode drive pins. This is
useful for additional sizing flexibility for pairing 2 displays - there are
many displays in the 110mm to 130mm size range.

### Controller V1.00 PCB

Arduino Nano microcontroller based main controller board.

![Controller V1.00 Board](Images/Controller%20V1.00%20Board.jpg)

Features:

* 8 multiplexed SPI master ports

  * Supports either shift registers or integrated display drivers
* 1 dedicated bidirectional (master or slave) SPI port
* I2C sensor ports
* Next \& Select buttons
* +36V \& -28V anode linear voltage regulators
* +5V \& -5V linear voltage regulators
* Configurable filament \& bias circuit
* 6-Band audio spectrum analyzer, stereo audio input

  * Circuit taken from the Technics SA-GX303 Receiver
* 10-pin low voltage AC transformer power input

  * Many 1990 to 2010 receivers contain a suitable transformer 

# Software

The software design aims to minimize the effort needed to use the diverse range of VFDs.

Features:

* Supports up to 16 shift register or 8 integrated driver displays
* LayoutFinder application for reverse engineering each unique display
* Demo application for random patterns
* Info application from various sensor data
* Other development, debug & test utilities

# Sensors

![Sensors](Images/Sensors.jpg)

## XR-1091

The Exar XR-1091 is a seven-band graphic equalizer display filter made in
low-noise CMOS. It sums left and right audio inputs and passes them
through switched-capacitor bandpass filters centred at 63Hz, 160Hz,
400Hz, 1kHz, 2.5kHz, 6.3kHz and 16kHz, with about 30dB of gain. It
provides eight peak-held outputs: one per band and one carrying the
overall peak. The outputs are referenced to 0V and can drive a 10kΩ
load. They sit at a typical 125mV offset with no signal and give a
typical 3.95V for a 125mVpk input or 5.2V for a 200mVpk input. An
internal R/C oscillator (about 400kHz with an external 1.46kΩ and 1nF)
removes the need for an external clock. It runs from ±5V to ±6V
supplies at about 10mA and comes in a 16-pin PDIP.

Due to a shortage of available pins on the Nano, the 16KHz band
output is not connected.

According to the SA-GX303 service manual the subsystem input supports
a standard RCA style Line In. For testing, a GY-MAX4466 Electret
Microphone Module picking up ambient sound worked perfectly.

## AHT10

The ASAIR AHT10 is a factory calibrated temperature and relative humidity
sensor with an I2C interface (address 0x38). It combines a MEMS capacitive
humidity element and an on-chip temperature sensor with a dedicated ASIC,
giving typical accuracies of ±2%RH and ±0.3°C over a 0 to 100%RH and
-40°C to 85°C range. Each measurement returns 20-bit humidity and
temperature values and takes about 80ms.

![Kronos System 55 Temperature & Humidity](Images/Kronos%20System%2055%20Temperature%20%26%20Humidity.jpg)


## Further Reading

* [**Wikipedia Vacuum Fluorescent Display**](https://en.wikipedia.org/wiki/Vacuum_fluorescent_display)
* [**Wikipedia 7-Segment Display**](https://en.wikipedia.org/wiki/Seven-segment_display)
* [**Wikipedia 14-Segment Display**](https://en.wikipedia.org/wiki/Fourteen-segment_display)

