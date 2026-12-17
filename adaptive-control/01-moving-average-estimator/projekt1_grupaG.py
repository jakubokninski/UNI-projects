"""
Sterowanie adaptacyjne - Projekt 1, grupa G.

Śledzenie sygnału rosnącego liniowo z zakłóceniami o rozkładzie trójkątnym
i zapominaniem radykalnym (średnia z H ostatnich pomiarów).

    sygnał prawdziwy:     X*_k = α·k
    sygnał zaszumiony:    X_k  = X*_k + z_k,   z_k ~ Tri(-A, 0, A),  Var z = A²/6
    estymator:            X̂_k  = (1/H) · Σ_{i=0}^{H-1} X_{k-i}
    kryterium:            MSE  = średnia (X̂_k - X*_k)²

Uruchomienie:  python projekt1_grupaG.py   (wykresy trafiają do katalogu figures/)
"""

from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

# ---------------------------------------------------------------- parametry
N = 1000                           # liczba próbek
ALPHA = 0.01                       # nachylenie sygnału prawdziwego
H_MAX = 100                        # badane horyzonty H = 1..100
K_START = H_MAX - 1                # MSE liczone dla k >= 99 (pełne okno dla każdego H)
VARIANCES = [0.05, 0.25, 1.0, 2.0]
SEED = 2026

FIG_DIR = Path(__file__).resolve().parent / "figures"

# kolory wykresów (jasne tło)
TRUE_C, NOISY_C, EST_C, HIST_C, MSE_C, OPT_C = "#111111", "#7fb3e0", "#d6336c", "#2a78d6", "#2a78d6", "#d62828"
plt.rcParams.update({
    "axes.grid": True, "grid.color": "#e1e0d9", "grid.linewidth": 0.6,
    "axes.spines.top": False, "axes.spines.right": False,
    "font.size": 11, "axes.titlesize": 12, "savefig.dpi": 170,
})


def true_signal(n, alpha):
    """X*_k = α·k dla k = 0..n-1."""
    return alpha * np.arange(n)


def triangular_noise(rng, variance, n):
    """Szum o rozkładzie trójkątnym na [-A, A] z modą 0.

    Var z = (a² + b² + c² - ab - ac - bc)/18, dla a = -A, b = A, c = 0
    daje to A²/6, więc A = sqrt(6 · Var z).
    """
    A = np.sqrt(6 * variance)
    return rng.triangular(-A, 0.0, A, n)


def moving_average(x, H):
    """Filtr z zapominaniem radykalnym - średnia z H ostatnich próbek.

    Dla k < H-1 uśredniamy wszystkie dostępne próbki x_0..x_k.
    """
    est = np.empty(len(x))
    for k in range(len(x)):
        est[k] = np.mean(x[max(0, k - H + 1):k + 1])
    return est


def mse(est, truth):
    return np.mean((est[K_START:] - truth[K_START:]) ** 2)


def tag(variance):
    return f"{variance:g}".replace(".", "_")


def save(fig, name):
    fig.tight_layout()
    fig.savefig(FIG_DIR / f"{name}.png")
    plt.close(fig)


def main():
    FIG_DIR.mkdir(exist_ok=True)
    rng = np.random.default_rng(SEED)
    k = np.arange(N)
    x_true = true_signal(N, ALPHA)
    h_values = np.arange(1, H_MAX + 1)

    # Rysunek 1: sygnał prawdziwy
    fig, ax = plt.subplots(figsize=(11, 4))
    ax.plot(k, x_true, color=TRUE_C, lw=1.8)
    ax.set(title="Sygnał prawdziwy", xlabel="k", ylabel="Amplituda", xlim=(0, N))
    save(fig, "sygnal_prawdziwy")

    print("Var z |   A   | średnia z | wariancja z | H_opt | MSE_min | MSE(H=1) | MSE(H=100)")
    for variance in VARIANCES:
        z = triangular_noise(rng, variance, N)
        x = x_true + z
        t = tag(variance)

        # histogram zakłóceń
        fig, ax = plt.subplots(figsize=(6.4, 3.6))
        ax.hist(z, bins=30, color=HIST_C, edgecolor="white")
        ax.set(title=f"Histogram szumu (Var z = {variance:g})", xlabel="z", ylabel="Liczność")
        save(fig, f"hist_{t}")

        # sygnał zaszumiony
        fig, ax = plt.subplots(figsize=(6.4, 3.6))
        ax.plot(k, x, color=NOISY_C, lw=0.6, ls="--")
        ax.set(title=f"Sygnał zaszumiony (Var z = {variance:g})", xlabel="k", ylabel="Amplituda",
               xlim=(0, N))
        save(fig, f"zaszumiony_{t}")

        # MSE w funkcji H i optymalny horyzont
        mse_values = np.array([mse(moving_average(x, H), x_true) for H in h_values])
        i_opt = int(np.argmin(mse_values))
        h_opt, mse_min = int(h_values[i_opt]), float(mse_values[i_opt])
        fig, ax = plt.subplots(figsize=(6.4, 3.6))
        ax.plot(h_values, mse_values, color=MSE_C, lw=1.6)
        ax.plot(h_opt, mse_min, "o", color=OPT_C, ms=6)
        ax.annotate(f"Optymalne H = {h_opt}\nMSE = {mse_min:.4f}", (h_opt, mse_min),
                    xytext=(10, 14), textcoords="offset points", color=OPT_C)
        ax.set(title="MSE w funkcji H", xlabel="H", ylabel="MSE", xlim=(1, H_MAX))
        save(fig, f"mse_{t}")

        # sygnał przefiltrowany dla H_opt
        x_hat = moving_average(x, h_opt)
        fig, ax = plt.subplots(figsize=(6.4, 3.6))
        ax.plot(k, x_hat, color=EST_C, lw=1.0)
        ax.set(title=f"Sygnał przefiltrowany (H = {h_opt})", xlabel="k",
               ylabel="Amplituda", xlim=(0, N))
        save(fig, f"przefiltrowany_{t}")

        # porównanie sygnałów
        fig, ax = plt.subplots(figsize=(11, 4.6))
        ax.plot(k, x, color=NOISY_C, lw=0.6, ls="--", label=r"$X_k$ (zaszumiony)")
        ax.plot(k, x_true, color=TRUE_C, lw=1.8, label=r"$X^*_k$ (prawdziwy)")
        ax.plot(k, x_hat, color=EST_C, lw=1.2, label=r"$\hat{X}_k$ (przefiltrowany)")
        ax.set(title=f"Porównanie sygnałów (Var z = {variance:g}, H = {h_opt})", xlabel="k",
               ylabel="Amplituda", xlim=(0, N))
        ax.legend(loc="upper left")
        save(fig, f"porownanie_{t}")

        print(f"{variance:5} | {np.sqrt(6 * variance):.3f} | {z.mean():9.4f} | {z.var():11.4f} | "
              f"{h_opt:5} | {mse_min:.4f} | {mse_values[0]:.4f} | {mse_values[-1]:.4f}")

    variance_study(rng, x_true, h_values)


def moving_average_fast(x, H):
    """Ta sama średnia co moving_average, ale dla wielu realizacji naraz (wiersze tablicy x).

    Korzysta z sum skumulowanych S_k = x_0 + ... + x_k: suma okna to S_k - S_{k-H}.
    """
    S = np.cumsum(x, axis=-1)
    est = np.empty_like(S)
    est[..., :H - 1] = S[..., :H - 1] / np.arange(1, H)
    est[..., H - 1] = S[..., H - 1] / H
    est[..., H:] = (S[..., H:] - S[..., :-H]) / H
    return est


def variance_study(rng, x_true, h_values):
    """MSE i H_opt w funkcji wariancji zakłóceń, uśrednione po M realizacjach szumu."""
    variances = np.round(np.arange(0.05, 3.0001, 0.05), 2)
    M = 100                     # liczba realizacji szumu dla każdej wariancji
    H_FIXED = 24                # stały horyzont do porównania (optymalny dla Var z = 1)

    h_opt_mean, mse_opt_mean, mse_fixed_mean = [], [], []
    h_opt_single, mse_opt_single = [], []
    for variance in variances:
        A = np.sqrt(6 * variance)
        x = x_true + rng.triangular(-A, 0.0, A, size=(M, N))      # M realizacji naraz
        # mse_curves[j, i] = MSE j-tej realizacji dla horyzontu h_values[i]
        mse_curves = np.stack([np.mean((moving_average_fast(x, H)[:, K_START:] - x_true[K_START:]) ** 2,
                                       axis=1) for H in h_values], axis=1)
        mean_curve = mse_curves.mean(axis=0)                       # MSE uśrednione po realizacjach
        i_opt = int(np.argmin(mean_curve))
        h_opt_mean.append(h_values[i_opt])
        mse_opt_mean.append(mean_curve[i_opt])
        mse_fixed_mean.append(mean_curve[H_FIXED - 1])
        i_single = int(np.argmin(mse_curves[0]))                   # pierwsza realizacja osobno
        h_opt_single.append(h_values[i_single])
        mse_opt_single.append(mse_curves[0, i_single])

    # wykres: MSE w funkcji wariancji
    fig, ax = plt.subplots(figsize=(9, 4.2))
    ax.plot(variances, mse_fixed_mean, color="#eb6834", lw=1.6, ls="--",
            label=f"stałe H = {H_FIXED} (średnia z {M} realizacji)")
    ax.plot(variances, mse_opt_mean, color=MSE_C, lw=1.8, marker="o", ms=3.5,
            label=f"optymalne H (średnia z {M} realizacji)")
    ax.scatter(variances, mse_opt_single, s=14, color="#898781", zorder=3,
               label="optymalne H (pojedyncza realizacja)")
    ax.set(title="MSE w funkcji wariancji zakłóceń", xlabel=r"$\sigma^2$", ylabel="MSE",
           xlim=(0, variances[-1]), ylim=(0, None))
    ax.legend(loc="upper left")
    save(fig, "mse_od_wariancji")

    # wykres: H_opt w funkcji wariancji
    fig, ax = plt.subplots(figsize=(9, 4.2))
    ax.plot(variances, h_opt_mean, color=MSE_C, lw=1.8, marker="o", ms=3.5,
            label=f"średnia z {M} realizacji")
    ax.scatter(variances, h_opt_single, s=14, color="#898781", zorder=3, label="pojedyncza realizacja")
    ax.set(title="Optymalny horyzont w funkcji wariancji zakłóceń", xlabel=r"$\sigma^2$",
           ylabel=r"$H_{opt}$", xlim=(0, variances[-1]), ylim=(0, None))
    ax.legend(loc="upper left")
    save(fig, "hopt_od_wariancji")

    print("\nVar z | H_opt (średnia) | MSE_min (średnia) | MSE(H=24) (średnia)")
    for v in (0.05, 0.25, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0):
        i = int(np.argmin(np.abs(variances - v)))
        print(f"{v:5} | {h_opt_mean[i]:15} | {mse_opt_mean[i]:17.4f} | {mse_fixed_mean[i]:.4f}")


if __name__ == "__main__":
    main()
