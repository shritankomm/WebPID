# WebPID

Interactive browser-based PID controller experiments. **Balance Lab** is the new main version; the original road/lateral-drift simulation remains unchanged and independently launchable.

## Launch

- **Balance Lab:** open [index.html](index.html) locally in a modern browser (download the raw file, then open it). No installation or build step.
- **Original:** open [web pid final commit.html](web%20pid%20final%20commit.html) locally.
- **GitHub Pages:** https://shritankomm.github.io/WebPID/ (enabled and browser-verified). Original: https://shritankomm.github.io/WebPID/web%20pid%20final%20commit.html .

## Balance Lab

The side view represents two coaxial wheels and an inverted pendulum. Adjust Kp, Ki, Kd; change robot configuration; apply a gust in either direction, automatic repeatable gusts, constant wind torque or repeatable sensor noise. Shift and Weave change the pitch reference for step and periodic tracking experiments. The optional speed feedback loop sets a bounded pitch target; the angle PID drives the axle to stabilize the body. Turn it off to experiment with angle-only feedback (position and speed may drift).

- Fixed 200 Hz physics integration, bounded motor force and integral anti-windup.
- Angle, target, error, wheel velocity, normalized motor command, P/I/D terms, trace and CSV export.
- Identical 4-degree initial tilt on reset; explicit fall cutoff and reset before restart.
- Presets: tuned PID, proportional only, PD and no control. Test in simulation before applying any gains to hardware.
- Accessible numeric gain inputs, textual states and recent data table. Responsive layout; no external dependencies in Balance Lab.

### Version 2.2 disturbances and layout

- **Auto Disturb:** seeded random timed pushes; reset restarts the same disturbance sequence.
- **Gust left/right:** brief signed external body torque.
- **Wind:** sustained external torque; compare P-only and PID behavior.
- **Shift / Weave:** step / sinusoidal reference challenges, not physical forces.
- **Clear:** remove disturbances and reference challenges. Standard run/reset and gain controls are visible together; optional motion controls are expandable.

Numerical checks passed for all disturbance modes, the no-control fall, and the unchanged controlled trial. Published desktop layout was tested; mobile layout remains to be verified.

## Classroom experiment

Select a robot profile and run a **Controlled Classroom Trial**: 12 seconds with a fixed push at 2 seconds, the same initial lean, zero speed setpoint and sensor noise off. Results are retained across resets. Use the pitch/error graph switch for absolute pitch versus target tracking error. Compare tuned PID to proportional only, and repeat with the other profile. Export measured data; compare peak pitch and recovery, explaining why the same gain values may behave differently. In a real robot, use a verified motor driver, IMU, power and safety cutoff; simulation gains are not directly transferable.

## Arduino teaching draft

[classroom/BalanceLab/BalanceLab.ino](classroom/BalanceLab/BalanceLab.ino) is a provisional Uno/Nano + MPU6050 + DRV8833 sketch with a clearly marked Kp/Ki/Kd tuning zone. Motors are disabled by default; never enable or use with students until actual hardware, polarity, voltage/current ratings, safety cutoff, and bench testing are verified by the instructor. Simulation force gains are not motor-PWM gains. The sketch has not been compiled on an Arduino toolchain or hardware-tested.

## Model

The planar cart–pendulum approximation integrates base displacement/velocity and body pitch/angular velocity. Gravity, inertia, linear damping, applied wheel force and external torque are coupled via a 2×2 mass matrix. The force has a saturation limit. Angle error = reference − measured angle; derivative is on measurement and the motor sign is reversed so the axle moves toward a positive lean. The speed loop sets the angle reference. Simplifications include rigid body, level floor, no yaw, no tire slip or detailed motor/battery electrical model. The fall threshold (~37°) is a simulation cutoff, not collision geometry.

## Development notes

December 2026: new implementation committed as a standalone root index; prior file retained exactly. Automated numerical integration checks on both profiles at 0.25 m/s for 60 seconds under signed impulses passed with the tuned PID gains (40, 4, 5); P-only and no-control cases triggered the simulated fall cutoff. Browser verification now confirms tuned PID completed 12 s with 6.1° peak, 2.66 s recovery, and 1.8% mean motor effort; P-only completed but did not recover (29.7° peak, 74.5% effort). These are simulated results only.

### Reproduce the numeric regression checks

Clone the repository and run `node tests/physics.test.cjs` from its root (no npm dependencies). The test executes the actual DOM-independent model in `index.html` and verifies nominal balancing, zero gains falling, gust, wind, shift, weave, seeded auto disturbances, active P/I/D contributions, and both robot profiles in signed 60-second forward-motion trials. Run it before changing the physics layer. It does not replace a browser accessibility/mobile test or physical hardware validation.

### Future ideas (not implemented)

- Optional 3D rendering/view of the same **2D physics** model, with orbit camera, two individually drawn wheels and labeled IMU axes; keep the 2D view as the default/offline fallback.
- Separate future physics extension for yaw/steering, wheel slip and independent motor dynamics, only after model validation. Do not imply a 3D visualization alone simulates these effects.
- Further classroom testing, teacher preset traces and verification on target school devices.
