%% Zadanie 4.3.3 - Ogrzewanie konwekcyjne i wentylacja powierzchni uzytkowej
%  Budynek: parter (Twew) ogrzewany grzejnikiem Pg i wentylowany (fp),
%  poddasze (Tp) nieogrzewane, ogrzewane tylko przez sufit.
%  CV = Pg, PV = Tp
%
%  Model dynamiki (4-12):
%   Cvw*dTwew/dt = Pg - K1*(Twew-Tzew) - Kp*(Twew-Tp) - cpp*rop*fp*(Twew-Tzew)
%   Cvp*dTp/dt   = Kp*(Twew-Tp) - Kd*(Tp-Tzew)
%
%  Wymaga tylko podstawowego MATLAB-a (ode45, eig) - bez Simulinka i Control Toolbox.

clear; clc; close all;

wariant = 'b';          % wybor zestawu dodatkowych zalozen: 'a', 'b', 'c', 'd'

%% ====== I czesc (identyfikacja) ==========================================
% wartosci nominalne (obliczeniowe) - jak w p. 4.3.1
TzewN = -20;            % oC
TwewN = 20;             % oC
TpN   = 15;             % oC
PgN   = 10000;          % W  (zapotrzebowanie budynku na cieplo 10 kW)
Aw    = 100;            % m2 powierzchnia uzytkowa
hw    = 2.5;            % m  wysokosc
Vw    = Aw*hw;          % m3 kubatura parteru
Vp    = Vw/4;           % m3 kubatura poddasza (ok. 1/4 parteru)
cpp   = 1000;           % J/(kg K) powietrze
rop   = 1.2;            % kg/m3    powietrze

% roznice temperatur w warunkach nominalnych
dTw = TwewN - TzewN;    % sciany i wentylacja: 40 K
dTs = TwewN - TpN;      % sufit:                5 K
dTd = TpN   - TzewN;    % dach:                35 K

% rownania statyczne (warunki nominalne):
%  (1) PgN = K1*dTw + Kp*dTs + cpp*rop*FpN*dTw
%  (2) Kp*dTs = Kd*dTd
% niewiadome: K1, Kp, Kd, FpN  -> 2 rownania, 4 niewiadome -> 2 dodatkowe zalozenia

switch wariant
    case 'a'
        % wymiana powietrza 2 razy na dobe, K1 = 2*Kd
        % (w ksiazce jest Vp - to pozostalosc z 4.3.2; tu wentylowany jest parter, wiec Vw)
        FpN = Vw/(24*60*60/2);
        Kf  = cpp*rop*FpN;
        % z (2): Kp = Kd*dTd/dTs, wstawiamy K1 = 2*Kd do (1):
        Kd  = (PgN - Kf*dTw) / (2*dTw + dTd);
        K1  = 2*Kd;
        Kp  = Kd*dTd/dTs;
    case 'b'
        % FpN = 0.01 m3/s, 60% ciepla tracone przez sciany
        FpN = 0.01;
        Kf  = cpp*rop*FpN;
        K1  = 0.6*PgN/dTw;
        Kp  = (PgN - K1*dTw - Kf*dTw)/dTs;     % uwaga: FpN > 0.083 -> Kp < 0
        Kd  = Kp*dTs/dTd;
    case 'c'
        % K1 = 3*Kp, wentylacja zabiera 20% ciepla
        FpN = 0.2*PgN/(cpp*rop*dTw);
        Kf  = cpp*rop*FpN;
        % K1*dTw + Kp*dTs = 0.8*PgN, K1 = 3*Kp
        Kp  = 0.8*PgN/(3*dTw + dTs);
        K1  = 3*Kp;
        Kd  = Kp*dTs/dTd;
    case 'd'
        % brak wentylacji (FpN = 0) -> model 4.3.1 z zalozeniem K1 = 3*Kp
        FpN = 0;
        Kf  = 0;
        Kp  = PgN/(3*dTw + dTs);
        K1  = 3*Kp;
        Kd  = Kp*dTs/dTd;
    otherwise
        error('Nieznany wariant');
end

% parametry "dynamiczne"
Cvw = cpp*rop*Vw;       % J/K
Cvp = cpp*rop*Vp;       % J/K

% --- weryfikacja identyfikacji ---
fprintf('Wariant %s:\n', wariant);
fprintf('  FpN = %.5f m3/s\n  K1 = %.2f W/K\n  Kp = %.2f W/K\n  Kd = %.2f W/K\n', FpN, K1, Kp, Kd);
r1 = PgN - K1*dTw - Kp*dTs - cpp*rop*FpN*dTw;
r2 = Kp*dTs - Kd*dTd;
fprintf('  reszty rownan statycznych: %.2e, %.2e (powinny byc 0)\n', r1, r2);
if any([K1 Kp Kd] <= 0)
    warning('Ujemny lub zerowy wspolczynnik - zalozenia sa bledne, model bedzie niepoprawny!');
end

%% ====== II czesc (punkt pracy) ===========================================
% warunki poczatkowe (wejscia)
Pg0   = PgN  * 1.0;     % np. 1.0, 0.7, 0.3
Tzew0 = TzewN + 0;      % np. 0, 10, 20
Fp0   = FpN  * 1.0;     % np. 1.0, 0.7, 0.3

% stan rownowagi - postac macierzowa 0 = A*x + B*u, x=[Twew; Tp], u=[Pg; Tzew]
Kf0 = cpp*rop*Fp0;
A = [-(K1+Kp+Kf0)/Cvw,   Kp/Cvw;
       Kp/Cvp,         -(Kp+Kd)/Cvp];
B = [ 1/Cvw,  (K1+Kf0)/Cvw;
      0,       Kd/Cvp];
u0 = [Pg0; Tzew0];
x0 = -A\(B*u0);
Twew0 = x0(1);  Tp0 = x0(2);
fprintf('Punkt pracy: Twew0 = %.3f oC, Tp0 = %.3f oC\n', Twew0, Tp0);
% kontrola: dla wejsc nominalnych musi wyjsc Twew0 = 20, Tp0 = 15

% wlasnosci dynamiczne (model zlinearyzowany przy fp = Fp0)
bieg = eig(A);
fprintf('Bieguny: %.3e, %.3e 1/s\n', bieg(1), bieg(2));
fprintf('Stale czasowe: %.0f s, %.0f s\n', -1/bieg(1), -1/bieg(2));

%% ====== III czesc (symulacja) ============================================
czas      = 20000;      % s czas symulacji
czas_skok = 2000;       % s moment wystapienia skoku
dPg   = 0.1*PgN;        % 0 lub np. 0.1*PgN
dTzew = 0;              % 0 lub np. 1
dFp   = 0;              % 0 lub np. 0.2*FpN

% wymuszenia skokowe
Pg   = @(t) Pg0   + dPg  *(t >= czas_skok);
Tzew = @(t) Tzew0 + dTzew*(t >= czas_skok);
Fp   = @(t) Fp0   + dFp  *(t >= czas_skok);

opcje = odeset('MaxStep', 10, 'RelTol', 1e-6);

% --- model podstawowy (nieliniowy, 2 rzad) ---
f = @(t,x) [ (Pg(t) - K1*(x(1)-Tzew(t)) - Kp*(x(1)-x(2)) ...
              - cpp*rop*Fp(t)*(x(1)-Tzew(t))) / Cvw ;
             (Kp*(x(1)-x(2)) - Kd*(x(2)-Tzew(t))) / Cvp ];
[t, x] = ode45(f, [0 czas], [Twew0; Tp0], opcje);
aTwew = x(:,1);
aTp   = x(:,2);

%% wykresy
figure('Color', 'w');
subplot(2,1,1);
plot(t, aTwew, 'r'); grid on;
title(sprintf('Twew - reakcja na skok Pg o %.0f W (wariant %s)', dPg, wariant));
xlabel('t [s]'); ylabel('T_{wew} [^oC]');

subplot(2,1,2);
plot(t, aTp, 'r'); grid on;
title('Tp - poddasze (PV)');
xlabel('t [s]'); ylabel('T_p [^oC]');

% nowy stan ustalony (kontrola z koncowka symulacji)
x_k = -A\(B*[Pg0+dPg; Tzew0+dTzew]);
fprintf('Nowy stan ustalony (z rownan statycznych, dFp=0): Twew = %.3f, Tp = %.3f\n', x_k(1), x_k(2));
fprintf('Koniec symulacji:                                  Twew = %.3f, Tp = %.3f\n', aTwew(end), aTp(end));
