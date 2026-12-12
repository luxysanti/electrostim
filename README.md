# electrostim

Transcutaneous electrical stimulation work aimed at evoking somatosensory responses for EEG/BCI experiments. The repo has two parts:

- **Demo stimulator:** a simplified, battery-powered breadboard build. It works and produced a repeatable sensory response on skin.
- **ElectroStimmy:** the full design (100 V compliance, galvanic isolation, MCU control). It has been fully simulated but not built yet.

Both use the same output idea: a voltage-controlled current source (VCCS) in series with a DC-blocking capacitor. The capacitor makes charge balance hold by construction: it can't pass net DC, so whatever charge goes into the tissue during the pulse comes back out during recovery.

Developed during my social service at the Laboratorio de Instrumentación Biomédica, ENES Juriquilla (UNAM), under the supervision of Dr. Octavio Díaz Hernández.

## Status

| Part | State |
| --- | --- |
| Demo stimulator | Built on a breadboard, working (50 Hz, 200 µs, 5 mA, sensation confirmed) |
| ElectroStimmy: simulations | All stages and the full chain simulated in LTspice, passing |
| ElectroStimmy: firmware | In progress (paused) |
| ElectroStimmy: PCB and hardware | Not started |

## Demo stimulator

Single low-side VCCS (TL082 op-amp + 2N7000 MOSFET, 100 Ω sense resistor → 5 mA hard ceiling) → series 1 µF DC-blocking capacitor → 100 kΩ bleed resistor across it for passive recovery. An Arduino Uno generates the pulse timing, scaled to the current reference by a 10:1 divider.

Power is entirely from floating 9 V batteries: a 4 × 9 V stack (~36 V) for the output stage and a ±9 V split supply for the op-amp.

- **Simulation** (`demo/simulations/DemoTest.asc`): charge delivered +191.8 nC, charge returned −198.4 nC, so the residual is about 3.5% and on the safe side (slightly more returned than delivered).
- **Bench:** early skin tests gave no sensation, even though the scope showed what looked like a correct 500 mV on the sense resistor. Two hidden faults explained it:
  - a leakage path in the breadboard (~8 kΩ) between the high-voltage rail and the MOSFET
  - a MOSFET whose gate oxide had been punctured by inductive spikes on turn-off

  A clean rebuild with a 100 nF capacitor across gate and source fixed both. The rebuilt circuit regulated flat across 1–5.1 kΩ loads and gave a clear, repeatable tingling at 50 Hz, 200 µs, 5 mA.

`demo/firmware/` is the PlatformIO (Arduino Uno) pulse generator: 0.5 s bursts of 50 Hz, 200 µs pulses, separated by 0.5 s of silence.

## ElectroStimmy (simulated, not built)

Signal chain: control MCU → digital isolator → patient-side MCU → VCCS → electrodes → C_block → GND.

The patient side runs off a 2S LiPo, which feeds an LT3757 boost to the 100 V compliance rail. Recovery is passive: a PhotoMOS switch with an LND150 current limiter discharges C_block back through the tissue between pulses.

| Sim | What it checks | Result |
| --- | --- | --- |
| SIM01VBoost | 7.4 V → 100 V boost | 98.6 V, 0.4% ripple |
| SIM02VCCS | VCCS + C_block + electrode model | 10 mA flat, loop stable |
| SIM03Recovery / SIM04MaxFreq | Recovery path, 50 Hz worst case | C_block discharges each cycle, no build-up |
| SIM05FaultOpen | Recovery switch fails open | Capacitor charges to the rail and stimulation stops on its own (no DC reaches the subject) |
| SIM06ChargeBalance | Charge balance at 50 Hz and 5 Hz | Residual < 0.5% of the electrode safe limit |
| SIM07FullChain | Full chain | 10 mA regulation held through 0.9 V rail droop |

![Full-chain simulation: 100 V rail start-up and 10 mA pulses](docs/images/sim07-full-chain.png)

More plots are in [`docs/images/`](docs/images/).

The BSS131 MOSFET symbol is in `electrostimmy/lib/`. Its model file (`n_channel_small_signal_240V_250V_400V_600V.lib`) is Infineon's and isn't included here, so download it from Infineon's site and put it next to the symbol. The LND150 and PhotoMOS models are written inline in the schematics.

## Repository layout

```
demo/firmware/            PlatformIO project (Arduino Uno pulse generator)
demo/simulations/         LTspice file for the demo circuit, with charge-balance measurements
electrostimmy/simulations LTspice files for each stage plus the full chain
electrostimmy/lib/        Custom LTspice symbol
docs/images/              Simulation screenshots
```

## Safety

This is a learning prototype, **not a medical device**. Don't use it on anyone.

- The demo has **no galvanic isolation**. It was only ever used on the bench, with an operator present, running entirely from floating batteries, and with the laptop unplugged from mains whenever electrodes were on skin.
- ElectroStimmy has never been built.
- Electrical stimulation through the chest or across the heart, or on anyone with an implanted device, is dangerous.

## License

Hardware and simulations: CERN-OHL-P-2.0 (see [LICENSE](LICENSE)). Firmware: MIT (see [demo/firmware/LICENSE](demo/firmware/LICENSE)).
