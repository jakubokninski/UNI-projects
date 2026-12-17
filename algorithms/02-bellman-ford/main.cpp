#include "Graph.h"
#include "GraphMatrix.h"
#include "GraphList.h"
#include "GraphIO.h"
#include "GraphGenerator.h"
#include "BellmanFord.h"
#include "Benchmark.h"

#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <limits>
#include <vector>
#include <sstream>

// === pomocnicze ===

static void printSeparator(const std::string& title = "") {
    std::cout << "\n";
    if (!title.empty()) std::cout << "--- " << title << " ---\n";
    else std::cout << "----------------------------------------\n";
}

// czysci stan strumienia po bledzie wczytywania
static void clearCin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int readInt(const std::string& prompt) {
    int x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) return x;
        std::cout << "Bledna wartosc, sprobuj ponownie.\n";
        clearCin();
    }
}

static double readDouble(const std::string& prompt) {
    double x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) return x;
        std::cout << "Bledna wartosc, sprobuj ponownie.\n";
        clearCin();
    }
}

static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    if (std::cin.peek() == '\n') std::cin.ignore();
    std::getline(std::cin, s);
    return s;
}

// wypisuje tabele dist/prev z wynikow BF
static void printBFResult(const BellmanFordResult& r) {
    std::cout << "\n  v |  dist  |  prev\n";
    std::cout << " ---+--------+-------\n";
    for (size_t i = 0; i < r.distance.size(); i++) {
        std::cout << std::setw(3) << i << " |";
        if (r.distance[i] >= std::numeric_limits<long long>::max() / 4) {
            std::cout << "   INF  |";
        } else {
            std::cout << std::setw(7) << r.distance[i] << " |";
        }
        std::cout << std::setw(6) << r.previous[i] << "\n";
    }
    if (r.hasNegativeCycle) {
        std::cout << "UWAGA: wykryto cykl ujemny osiagalny ze zrodla\n";
    }
}

// odtwarza i wypisuje sciezke z prev[]
static void printPath(const BellmanFordResult& r, int source, int target) {
    if (r.distance[target] >= std::numeric_limits<long long>::max() / 4) {
        std::cout << "Brak sciezki z " << source << " do " << target << "\n";
        return;
    }
    std::vector<int> path;
    int cur = target;
    while (cur != -1) {
        path.push_back(cur);
        if (cur == source) break;
        cur = r.previous[cur];
    }
    if (path.empty() || path.back() != source) {
        std::cout << "Brak sciezki z " << source << " do " << target << "\n";
        return;
    }
    std::cout << "Sciezka: ";
    for (auto it = path.rbegin(); it != path.rend(); ++it) {
        if (it != path.rbegin()) std::cout << " -> ";
        std::cout << *it;
    }
    std::cout << ", dlugosc " << r.distance[target] << "\n";
}

// === tryb demo nieinteraktywny ===

static void runDemo() {
    std::cout << "================================================\n";
    std::cout << " DEMO - grafy w dwoch reprezentacjach + Bellman-Ford\n";
    std::cout << "================================================\n";

    // graf z sekcji "Sprawdzanie poprawnosci" w CLAUDE.md
    // oczekiwany wynik BF od 0: dist = [0, 3, 1, 4, INF]
    int V = 5;
    auto edges = std::vector<std::tuple<int,int,int>>{
        {0, 1, 4},
        {0, 2, 1},
        {2, 1, 2},
        {1, 3, 1},
        {2, 3, 5}
    };

    printSeparator("1. Obie reprezentacje na tym samym grafie");
    GraphMatrix gm(V);
    GraphList gl(V);
    for (auto& e : edges) {
        gm.addEdge(std::get<0>(e), std::get<1>(e), std::get<2>(e));
        gl.addEdge(std::get<0>(e), std::get<1>(e), std::get<2>(e));
    }
    gm.print();
    std::cout << "\n";
    gl.print();

    printSeparator("2. Podstawowe operacje");
    std::cout << "hasEdge(0,1) na macierzy: " << (gm.hasEdge(0,1) ? "tak" : "nie") << "\n";
    std::cout << "hasEdge(0,1) na liscie:   " << (gl.hasEdge(0,1) ? "tak" : "nie") << "\n";
    std::cout << "getWeight(2,3) na macierzy: " << gm.getWeight(2,3) << "\n";
    std::cout << "getWeight(2,3) na liscie:   " << gl.getWeight(2,3) << "\n";
    std::cout << "neighbors(0) na macierzy: ";
    for (auto& p : gm.neighbors(0)) std::cout << "(" << p.first << ",w=" << p.second << ") ";
    std::cout << "\n";
    std::cout << "neighbors(0) na liscie:   ";
    for (auto& p : gl.neighbors(0)) std::cout << "(" << p.first << ",w=" << p.second << ") ";
    std::cout << "\n";

    printSeparator("3. Bellman-Ford od wierzcholka 0 (reprezentacja macierzowa)");
    BellmanFordResult r1 = bellmanFord(gm, 0);
    printBFResult(r1);

    printSeparator("4. Bellman-Ford od wierzcholka 0 (reprezentacja listowa) - powinien dac to samo");
    BellmanFordResult r2 = bellmanFord(gl, 0);
    printBFResult(r2);

    printSeparator("5. Odtworzone sciezki z wierzcholka 0");
    for (int t = 0; t < V; t++) printPath(r1, 0, t);

    printSeparator("6. Weryfikacja - oczekiwane: dist[0]=0, dist[1]=3, dist[2]=1, dist[3]=4, dist[4]=INF");
    bool ok = (r1.distance[0] == 0 && r1.distance[1] == 3 && r1.distance[2] == 1 && r1.distance[3] == 4);
    std::cout << (ok ? "OK - wyniki zgodne z oczekiwaniem" : "BLAD - wyniki niezgodne") << "\n";

    printSeparator("7. Wczytanie grafu z pliku examples/graph_small.txt");
    std::unique_ptr<Graph> loaded;
    if (loadFromFile("examples/graph_small.txt", loaded, Representation::List)) {
        loaded->print();
        BellmanFordResult r3 = bellmanFord(*loaded, 0);
        printBFResult(r3);
    }

    printSeparator("8. Losowy graf 6 wierzcholkow, gestosc 0.5");
    GraphList glRand(6);
    GraphGenerator::fill(glRand, 0.5, 1, 10, 42);
    glRand.print();
    BellmanFordResult r4 = bellmanFord(glRand, 0);
    printBFResult(r4);

    std::cout << "\n=== Koniec demo ===\n";
}

// === tryb interaktywny ===

// stan menu - jeden graf, mozna przelaczac reprezentacje
struct MenuState {
    std::unique_ptr<Graph> graph;
    Representation repr = Representation::List;
    int V = 0;
};

static void menuCreateGraph(MenuState& st) {
    int n = readInt("Podaj liczbe wierzcholkow: ");
    if (n <= 0) { std::cout << "Niepoprawna wartosc.\n"; return; }
    if (st.repr == Representation::Matrix) st.graph = std::make_unique<GraphMatrix>(n);
    else                                   st.graph = std::make_unique<GraphList>(n);
    st.V = n;
    std::cout << "Utworzono pusty graf o " << n << " wierzcholkach.\n";
}

static void menuAddEdge(MenuState& st) {
    if (!st.graph) { std::cout << "Najpierw utworz graf.\n"; return; }
    int u = readInt("u: ");
    int v = readInt("v: ");
    int w = readInt("waga: ");
    if (u < 0 || u >= st.V || v < 0 || v >= st.V) {
        std::cout << "Wierzcholek poza zakresem [0," << (st.V - 1) << "]\n";
        return;
    }
    st.graph->addEdge(u, v, w);
    std::cout << "Dodano krawedz " << u << "->" << v << " (w=" << w << ").\n";
}

static void menuLoadFromFile(MenuState& st) {
    std::string path = readLine("Sciezka do pliku: ");
    std::unique_ptr<Graph> g;
    if (loadFromFile(path, g, st.repr)) {
        st.graph = std::move(g);
        st.V = st.graph->vertexCount();
        std::cout << "Wczytano graf z pliku (" << st.V << " wierzcholkow).\n";
    }
}

static void menuGenerate(MenuState& st) {
    int n = readInt("Liczba wierzcholkow: ");
    double d = readDouble("Gestosc [0..1]: ");
    if (n <= 0) { std::cout << "Niepoprawna wartosc.\n"; return; }
    if (st.repr == Representation::Matrix) st.graph = std::make_unique<GraphMatrix>(n);
    else                                   st.graph = std::make_unique<GraphList>(n);
    st.V = n;
    GraphGenerator::fill(*st.graph, d, 1, 100, 42);
    std::cout << "Wygenerowano graf V=" << n << ", gestosc=" << d << ".\n";
}

static void menuPrintMatrix(MenuState& st) {
    if (!st.graph) { std::cout << "Brak grafu.\n"; return; }
    // jezeli aktualnie lista - skonwertuj do macierzy na potrzeby wypisania
    if (st.repr == Representation::Matrix) {
        st.graph->print();
    } else {
        GraphMatrix tmp(st.V);
        for (int u = 0; u < st.V; u++) {
            for (auto& p : st.graph->neighbors(u)) tmp.addEdge(u, p.first, p.second);
        }
        tmp.print();
    }
}

static void menuPrintList(MenuState& st) {
    if (!st.graph) { std::cout << "Brak grafu.\n"; return; }
    if (st.repr == Representation::List) {
        st.graph->print();
    } else {
        GraphList tmp(st.V);
        for (int u = 0; u < st.V; u++) {
            for (auto& p : st.graph->neighbors(u)) tmp.addEdge(u, p.first, p.second);
        }
        tmp.print();
    }
}

static BellmanFordResult lastResult;
static int lastSource = -1;

static void menuRunBF(MenuState& st) {
    if (!st.graph) { std::cout << "Brak grafu.\n"; return; }
    int s = readInt("Zrodlo: ");
    if (s < 0 || s >= st.V) { std::cout << "Poza zakresem.\n"; return; }
    lastResult = bellmanFord(*st.graph, s);
    lastSource = s;
    printBFResult(lastResult);
}

static void menuShowPath(MenuState& st) {
    if (lastSource < 0) { std::cout << "Najpierw uruchom Bellman-Ford (opcja 7).\n"; return; }
    int t = readInt("Cel: ");
    if (t < 0 || t >= st.V) { std::cout << "Poza zakresem.\n"; return; }
    printPath(lastResult, lastSource, t);
}

static void menuSwitchRepr(MenuState& st) {
    if (!st.graph) {
        st.repr = (st.repr == Representation::Matrix) ? Representation::List : Representation::Matrix;
        std::cout << "Przelaczono reprezentacje (brak grafu - tylko zmiana ustawienia).\n";
        return;
    }
    // konwersja: przelacz typ i przepisz krawedzie
    std::unique_ptr<Graph> next;
    if (st.repr == Representation::Matrix) {
        next = std::make_unique<GraphList>(st.V);
        st.repr = Representation::List;
    } else {
        next = std::make_unique<GraphMatrix>(st.V);
        st.repr = Representation::Matrix;
    }
    for (int u = 0; u < st.V; u++) {
        for (auto& p : st.graph->neighbors(u)) next->addEdge(u, p.first, p.second);
    }
    st.graph = std::move(next);
    std::cout << "Aktualna reprezentacja: "
              << (st.repr == Representation::Matrix ? "macierz" : "lista") << "\n";
}

static void runInteractive() {
    MenuState st;
    while (true) {
        std::cout << "\n=== MENU (reprezentacja: "
                  << (st.repr == Representation::Matrix ? "macierz" : "lista") << ") ===\n";
        std::cout << "1. Utworz nowy graf\n";
        std::cout << "2. Dodaj krawedz\n";
        std::cout << "3. Wczytaj graf z pliku\n";
        std::cout << "4. Wygeneruj losowy graf\n";
        std::cout << "5. Wypisz reprezentacje macierzowa\n";
        std::cout << "6. Wypisz reprezentacje listowa\n";
        std::cout << "7. Uruchom Bellman-Ford\n";
        std::cout << "8. Pokaz najkrotsza sciezke do wybranego wierzcholka\n";
        std::cout << "9. Przelacz reprezentacje (macierz <-> lista)\n";
        std::cout << "0. Wyjscie\n";
        int opt = readInt("Wybierz opcje: ");
        switch (opt) {
            case 1: menuCreateGraph(st); break;
            case 2: menuAddEdge(st); break;
            case 3: menuLoadFromFile(st); break;
            case 4: menuGenerate(st); break;
            case 5: menuPrintMatrix(st); break;
            case 6: menuPrintList(st); break;
            case 7: menuRunBF(st); break;
            case 8: menuShowPath(st); break;
            case 9: menuSwitchRepr(st); break;
            case 0: std::cout << "Koniec.\n"; return;
            default: std::cout << "Nieznana opcja.\n";
        }
    }
}

// === main ===

int main(int argc, char** argv) {
    if (argc >= 2) {
        std::string mode = argv[1];
        if (mode == "demo") {
            runDemo();
            return 0;
        }
        if (mode == "benchmark") {
            bool quick = (argc >= 3 && std::string(argv[2]) == "quick");
            std::string path = quick ? "results/results_quick.csv" : "results/results.csv";
            runBenchmark(path, quick);
            return 0;
        }
        std::cerr << "Nieznany tryb: " << mode << "\n";
        std::cerr << "Uzycie: " << argv[0] << " [demo|benchmark [quick]]\n";
        return 1;
    }
    runInteractive();
    return 0;
}
