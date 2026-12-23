# WebPID

Interactive browser-based PID controller experiments. **Balance Lab** is the new main version; the original road/lateral-drift simulation remains unchanged and independently launchable.

## Launch

- **Balance Lab:** open [index.html](index.html) locally in a modern browser (download the raw file, then open it). No installation or build step.
- **Original:** open [web pid final commit.html](web%20pid%20final%20commit.html) locally.
- **GitHub Pages:** the intended site is https://shritankomm.github.io/WebPID/ . Repository owner: Settings → Pages → Deploy from a branch → main, /(root) → Save. Wait for the Pages deployment. Once configured, the original is accessible at https://shritankomm.github.io/WebPID/web%20pid%20final%20commit.html . Do not assume Pages is deployed until its status is green.

## Balance Lab

The side view represents two coaxial wheels and an inverted pendulum. Adjust Kp, Ki, Kd; change robot configuration; apply an identical push in either direction; turn on constant torque bias or repeatable sensor noise. The optional speed feedback loop sets a bounded pitch target; the angle PID drives the axle to stabilize the body. Turn it off to experiment with angle-only feedback (position and speed may drift).

- Fixed 200 Hz physics integration, bounded motor force and integral anti-windup.
- Angle, target, error, wheel velocity, normalized motor command, P/I/D terms, trace and CSV export.
- Identical 4-degree initial tilt on reset; explicit fall cutoff and reset before restart.
- Presets: tuned PID, proportional only, PD and no control. Test in simulation before applying any gains to hardware.
- Accessible numeric gain inputs, textual states and recent data table. Responsive layout; no external dependencies in Balance Lab.

## Classroom experiment

Select a robot profile; reset and apply a repeatable push approximately two seconds into the trial. Compare tuned PID to proportional only, and repeat with the other profile. Export measured data; compare peak pitch and recovery, explaining why the same gain values may behave differently. In a real robot, use a verified motor driver, IMU, power and safety cutoff; simulation gains are not directly transferable.

## Model

The planar cart–pendulum approximation integrates base displacement/velocity and body pitch/angular velocity. Gravity, inertia, linear damping, applied wheel force and external torque are coupled via a 2×2 mass matrix. The force has a saturation limit. Angle error = reference − measured angle; derivative is on measurement and the motor sign is reversed so the axle moves toward a positive lean. The speed loop sets the angle reference. Simplifications include rigid body, level floor, no yaw, no tire slip or detailed motor/battery electrical model. The fall threshold (~37°) is a simulation cutoff, not collision geometry.

## Development notes

December 2026: new implementation committed as a standalone root index; prior file retained exactly. Automated numerical integration checks on both profiles at 0.25 m/s for 60 seconds under signed impulses passed with the tuned PID gains (40, 4, 5); P-only and no-control cases triggered the simulated fall cutoff. Browser and real hardware verification remain separate tasks.

### Future ideas (not implemented)

- Optional 3D rendering/view of the same **2D physics** model, with orbit camera, two individually drawn wheels and labeled IMU axes; keep the 2D view as the default/offline fallback.
- Separate future physics extension for yaw/steering, wheel slip and independent motor dynamics, only after model validation. Do not imply a 3D visualization alone simulates these effects.
- Further classroom testing, teacher preset traces and verification on target school devices.
