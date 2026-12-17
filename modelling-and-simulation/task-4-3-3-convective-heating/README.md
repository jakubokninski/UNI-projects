# Convective heating and ventilation of a building

A dynamic model of a two-zone building: a heated and ventilated ground floor (Twew) and an unheated attic (Tp) warmed only through the ceiling.

- Model parameters are identified from nominal conditions.
- Equilibrium points are computed for several operating points.
- Step responses to changes in outdoor temperature, heater power and ventilation flow are simulated.

**Findings:** the response depends on the operating point only through the one nonlinear term, the ventilation heat loss cₚρₚfₚ(Twew − Tzew). So responses to steps in outdoor temperature or heating power overlap at equal ventilation flow, while steps in ventilation flow do not. The attic reacts more slowly than the floor below it.

## Files

- `zad_4_3_3.m`: model, equilibrium points and simulation (`ode45`, `eig`)
- `report.pdf`: report (Polish)

## How to run

Run `zad_4_3_3.m` in MATLAB. Only base MATLAB is needed (no Simulink or Control Toolbox). Set `wariant` at the top to `'a'`–`'d'` to pick a variant of the assumptions.
