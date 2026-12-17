import sys
import machine
import time

N_MAX = 100000

# CPython >= 3.11 odmawia zamiany na tekst liczb majacych ponad 4300 cyfr.
# Funkcja hassatr zdejmujemy limit cyfr w liczbe. Ta funkcja sprawdza czy w obiekcie sys 
# istnieje funkcja o podanej nazwie. Jesli tak, zdejmujemy limit cyfr. W MicroPython funkcja zwroci False 
# i nie bedzie zadnego efektu.
if hasattr(sys, "set_int_max_str_digits"):
    sys.set_int_max_str_digits(0)


def _sprawdz_n(n):
    # Zglasza ValueError, jesli n nie jest liczba calkowita >= 0
    if isinstance(n, bool) or not isinstance(n, int) or n < 0:
        raise ValueError("wykladnik n musi byc liczba calkowita >= 0")


def potega_naiwna(a, n):
    #Zwraca tuple (wynik, liczba_mnozen). Liczba mnozen = n - 1 (dla n = 0: 0).
    _sprawdz_n(n)
    if n == 0:
        return 1, 0
    wynik = a
    mnozenia = 0
    for _ in range(n - 1):
        wynik = wynik * a
        mnozenia += 1
    return wynik, mnozenia


def potega_szybka(a, n):
    _sprawdz_n(n)
    wynik = None
    podstawa = a
    mnozenia = 0
    while n > 0:
        if n % 2 == 1:
            if wynik is None:
                wynik = podstawa
            else:
                wynik = wynik * podstawa
                mnozenia += 1
        n = n // 2
        if n > 0:             
            podstawa = podstawa * podstawa
            mnozenia += 1
    if wynik is None:                   # n == 0 -> a^0 = 1
        wynik = 1
    return wynik, mnozenia


def zmierz_czas_ms(funkcja, a, n, powtorzenia):
    """Zwraca laczny czas [ms] wykonania funkcja(a, n) 'powtorzenia' razy. Stosujemy te powtorzenia, 
    poniewaz dla malych a i n czas wykonania jest bardzo krotki. 
    Dzieki temu uzyskujemy bardziej wiarygodny pomiar."""
    t0 = time.ticks_ms()
    for _ in range(powtorzenia):
        funkcja(a, n)
    return time.ticks_diff(time.ticks_ms(), t0)

def _blad_wartosci(funkcja, a, n):
    #True, jesli funkcja(a, n) zglasza ValueError.
    try:
        funkcja(a, n)
    except ValueError:
        return True
    return False


def testy():

    # 1. Zwyczajne przypadki
    assert potega_szybka(2, 10)[0] == 1024
    assert potega_szybka(3, 13)[0] == 3 ** 13
    assert potega_szybka(-2, 7)[0] == -128              # ujemna podstawa
    assert abs(potega_szybka(1.1, 20)[0] - 1.1 ** 20) < 1e-4
    # 2. przypdki brzegowe
    assert potega_szybka(5, 0) == (1, 0)                # a^0 = 1, 0 mnozen
    assert potega_szybka(0, 0) == (1, 0)                # przyjeta konwencja 0^0 = 1
    assert potega_szybka(7, 1) == (7, 0)                # a^1 = a, 0 mnozen
    assert potega_szybka(0, 5)[0] == 0
    # 3. liczba mnozen
    assert potega_szybka(2, 2)[1] == 1
    assert potega_szybka(2, 13)[1] == 5
    assert potega_szybka(2, 1000)[1] == 14
    assert potega_naiwna(2, 13) == (8192, 12)
    assert potega_naiwna(2, 0) == (1, 0)
    # 4. obie metody daja ten sam wynik
    for n in range(0, 65):
        assert potega_naiwna(3, n)[0] == potega_szybka(3, n)[0] == 3 ** n
    # 5. bledne dane -> ValueError
    assert _blad_wartosci(potega_szybka, 2, -1)         # n ujemne
    assert _blad_wartosci(potega_szybka, 2, 2.5)        # n niecalkowite
    assert _blad_wartosci(potega_szybka, 2, "3")        # n jako tekst
    assert _blad_wartosci(potega_naiwna, 2, -1)
    assert _blad_wartosci(potega_naiwna, 2, 2.5)
    print("Testy OK")

def opis_liczby(x):
    """Tekst do wyswietlenia; bardzo dlugie liczby sa skracane."""
    try:
        s = str(x)
    except ValueError:
        return "(liczba zbyt dluga do wyswietlenia)"
    if len(s) > 50:
        return "{}...{} ({} cyfr)".format(s[:15], s[-15:], len(s))
    return s


def wczytaj_podstawe(tekst):
    # Zmienia tekst na int lub float
    tekst = tekst.strip()
    try:
        return int(tekst)
    except ValueError:
        return float(tekst)


def main():
    print()
    print("Szybkie potegowanie a^n - przyklady")
    print("{:>6} {:>5} | {:>24} | {:>8} | {:>8}".format(
        "a", "n", "a^n", "szybko", "naiwnie"))
    for a, n in ((2, 10), (3, 13), (1.5, 20), (-2, 7), (5, 0), (2, 1000)):
        w, m_szybko = potega_szybka(a, n)
        _, m_naiwnie = potega_naiwna(a, n)
        print("{:>6} {:>5} | {:>24} | {:>8} | {:>8}".format(
            a, n, opis_liczby(w)[:24], m_szybko, m_naiwnie))

    print()
    print("Pomiar czasu (a = 1.0000001, float)")
    if sys.platform == "esp8266":
        powtorzenia = 2
    else:
        powtorzenia = 100
    print("{:>7} | {:>12} | {:>12} | (laczny czas {} powtorzen)".format(
        "n", "naiwnie [ms]", "szybko [ms]", powtorzenia))
    for n in (1000, 10000, 100000):
        t_naiwnie = zmierz_czas_ms(potega_naiwna, 1.0000001, n, powtorzenia)
        t_szybko = zmierz_czas_ms(potega_szybka, 1.0000001, n, powtorzenia)
        print("{:>7} | {:>12} | {:>12} |".format(n, t_naiwnie, t_szybko))

    print()
    print("Oblicz wlasne a^n (pusta linia konczy program)")
    while True:
        try:
            tekst_a = input("Podaj podstawe a: ")
            if tekst_a.strip() == "":
                break
            a = wczytaj_podstawe(tekst_a)
            tekst_n = input("Podaj wykladnik n (0..{}): ".format(N_MAX))
            n = int(tekst_n.strip())
            if n > N_MAX:
                print("Blad: n moze wynosic najwyzej {}.".format(N_MAX))
                continue
            w, m_szybko = potega_szybka(a, n)
            _, m_naiwnie = potega_naiwna(a, n)
            print("{}^{} = {}".format(a, n, opis_liczby(w)))
            print("mnozenia: szybko {}, naiwnie {}".format(m_szybko, m_naiwnie))
        except ValueError as e:
            print("Blad danych: {}".format(e))
        except MemoryError:             # na ESP8266: za duzy wynik dla okolo40 kB RAM
            print("Blad: za malo pamieci - wybierz mniejsze a lub n.")
        except (EOFError, KeyboardInterrupt):
            print()
            break
    print("Koniec programu.")


testy()
main()
