CYFRY = "0123456789ABCDEF"
MIN_L, MAX_L = 0, 65535
SYSTEMY = {"B": (2, "BIN"), "H": (16, "HEX")}


def dec_na_system(liczba, podstawa):
    if liczba == 0:
        return "0"
    wynik = ""
    while liczba > 0:
        reszta = liczba % podstawa
        wynik = CYFRY[reszta] + wynik
        liczba = liczba // podstawa
    return wynik


def grupuj_bity(bity):
    brakuje = (4 - len(bity) % 4) % 4
    bity = "0" * brakuje + bity
    grupy = []
    for i in range(0, len(bity), 4):
        grupy.append(bity[i:i + 4])
    return " ".join(grupy)


def sprawdz_liczbe(tekst):
    """Zwraca (liczba, None) albo (None, komunikat bledu)."""
    tekst = tekst.strip()
    if tekst == "":
        return None, "nie podano liczby"
    try:
        liczba = int(tekst)
    except ValueError:
        return None, "'{}' nie jest liczba calkowita".format(tekst)
    if liczba < 0:
        return None, "liczba ujemna, dozwolony zakres to {}..{}".format(MIN_L, MAX_L)
    if liczba > MAX_L:
        return None, "liczba spoza zakresu {}..{}".format(MIN_L, MAX_L)
    return liczba, None


def sprawdz_wybor(tekst, dozwolone):
    wybor = tekst.strip().upper()
    if wybor in dozwolone:
        return wybor, None
    return None, "wybierz jedna z opcji: {}".format(", ".join(dozwolone))


def opis_wyniku(liczba, system):
    podstawa, nazwa = SYSTEMY[system]
    wynik = dec_na_system(liczba, podstawa)
    if podstawa == 2:
        wynik = grupuj_bity(wynik)
    return "{} (DEC) = {} ({})".format(liczba, wynik, nazwa)


def test():
    for n in (0, 1, 2, 10, 15, 16, 156, 255, 256, 4095, 4096, 65534, 65535):
        assert dec_na_system(n, 2) == bin(n)[2:], n
        assert dec_na_system(n, 16) == hex(n)[2:].upper(), n

    assert grupuj_bity("0") == "0000"
    assert grupuj_bity("101") == "0101"
    assert grupuj_bity("10011100") == "1001 1100"
    assert grupuj_bity("10000") == "0001 0000"
    assert grupuj_bity(dec_na_system(65535, 2)) == "1111 1111 1111 1111"

    assert sprawdz_liczbe("0") == (0, None)
    assert sprawdz_liczbe("65535") == (65535, None)
    assert sprawdz_liczbe(" 156 ") == (156, None)
    for zly in ("abc", "12.5", "", "   ", "-1", "65536", "0x10", "1 0"):
        liczba, blad = sprawdz_liczbe(zly)
        assert liczba is None and blad is not None, zly
    assert "ujemna" in sprawdz_liczbe("-1")[1]
    assert "zakresu" in sprawdz_liczbe("65536")[1]

    assert sprawdz_wybor("b", ["B", "H"]) == ("B", None)
    assert sprawdz_wybor(" h ", ["B", "H"]) == ("H", None)
    assert sprawdz_wybor("x", ["B", "H"])[0] is None
    assert sprawdz_wybor("", ["D", "N", "K"])[0] is None

    assert opis_wyniku(156, "B") == "156 (DEC) = 1001 1100 (BIN)"
    assert opis_wyniku(156, "H") == "156 (DEC) = 9C (HEX)"
    print("Testy OK")


def wczytaj_liczbe():
    while True:
        tekst = input("Podaj liczbe dziesietna ({}-{}): ".format(MIN_L, MAX_L))
        liczba, blad = sprawdz_liczbe(tekst)
        if blad is None:
            return liczba
        print("  Blad: {}.".format(blad))


def wczytaj_wybor(komunikat, dozwolone):
    while True:
        wybor, blad = sprawdz_wybor(input(komunikat), dozwolone)
        if blad is None:
            return wybor
        print("  Blad: {}.".format(blad))


def main():
    pytanie_system = "System docelowy? [B] dwojkowy, [H] szesnastkowy: "
    pytanie_dalej = "[D] drugi system, [N] nowa liczba, [K] koniec: "
    print("=== Konwerter DEC -> BIN / HEX ===")
    try:
        liczba = wczytaj_liczbe()
        system = wczytaj_wybor(pytanie_system, ["B", "H"])
        while True:
            print("  " + opis_wyniku(liczba, system))
            dalej = wczytaj_wybor(pytanie_dalej, ["D", "N", "K"])
            if dalej == "K":
                break
            if dalej == "D":
                if system == "B":
                    system = "H"
                else:
                    system = "B"
            else:
                liczba = wczytaj_liczbe()
                system = wczytaj_wybor(pytanie_system, ["B", "H"])
    except (EOFError, KeyboardInterrupt):
        print()
    print("Koniec programu.")


test()
main()
