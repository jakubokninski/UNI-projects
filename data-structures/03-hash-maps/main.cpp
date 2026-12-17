// Author: Jakub Okniński
#include "HashAVL.hpp"
#include "HashLinear.hpp"
#include "HashList.hpp"
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <vector>

using namespace std::chrono;

struct BenchmarkResult {
  long long insert_linear;
  long long remove_linear;
  long long insert_list;
  long long remove_list;
  long long insert_avl;
  long long remove_avl;
};

BenchmarkResult runBenchmark(unsigned int seed, int num_operations) {
  std::mt19937 gen(seed);
  std::uniform_int_distribution<int> dist(
      1, num_operations * 10); // Losowe klucze z przedzialu [1, 10N]

  std::vector<int> keys(num_operations);
  for (int i = 0; i < num_operations; ++i) {
    keys[i] = dist(gen);
  }

  HashLinear hl;
  HashList hlist;
  HashAVL havl;

  BenchmarkResult res;

  // --- LINEAR PROBING ---
  auto start = high_resolution_clock::now();
  for (int k : keys)
    hl.insert(k, k);
  auto end = high_resolution_clock::now();
  res.insert_linear = duration_cast<nanoseconds>(end - start).count();

  start = high_resolution_clock::now();
  for (int k : keys)
    hl.remove(k);
  end = high_resolution_clock::now();
  res.remove_linear = duration_cast<nanoseconds>(end - start).count();

  // --- SEPARATE CHAINING (LIST) ---
  start = high_resolution_clock::now();
  for (int k : keys)
    hlist.insert(k, k);
  end = high_resolution_clock::now();
  res.insert_list = duration_cast<nanoseconds>(end - start).count();

  start = high_resolution_clock::now();
  for (int k : keys)
    hlist.remove(k);
  end = high_resolution_clock::now();
  res.remove_list = duration_cast<nanoseconds>(end - start).count();

  // --- SEPARATE CHAINING (AVL) ---
  start = high_resolution_clock::now();
  for (int k : keys)
    havl.insert(k, k);
  end = high_resolution_clock::now();
  res.insert_avl = duration_cast<nanoseconds>(end - start).count();

  start = high_resolution_clock::now();
  for (int k : keys)
    havl.remove(k);
  end = high_resolution_clock::now();
  res.remove_avl = duration_cast<nanoseconds>(end - start).count();

  return res;
}

int main() {
  unsigned int seed;
  std::cout << "Podaj seed: ";
  std::cin >> seed;

  std::vector<int> sizes = {5000,  10000, 15000, 20000, 25000, 30000, 35000,
                            40000, 50000, 60000, 70000, 80000, 90000, 100000};

  std::ofstream insert_file("wyniki_insert.csv",
                            std::ios::out | std::ios::trunc);
  std::ofstream remove_file("wyniki_remove.csv",
                            std::ios::out | std::ios::trunc);

  if (!insert_file.is_open() || !remove_file.is_open()) {
    std::cerr << "Blad otwarcia CSV!\n";
    return 1;
  }

  insert_file << "Size,LinearProbing,ChainList,ChainAVL\n";
  remove_file << "Size,LinearProbing,ChainList,ChainAVL\n";

  std::cout << "Rozpoczynanie pomiarow\n";
  for (int size : sizes) {
    std::cout << "N = " << size << "...\n";
    BenchmarkResult res = runBenchmark(seed, size);
    insert_file << size << "," << res.insert_linear << "," << res.insert_list
                << "," << res.insert_avl << "\n";
    remove_file << size << "," << res.remove_linear << "," << res.remove_list
                << "," << res.remove_avl << "\n";
  }

  insert_file.close();
  remove_file.close();
  std::cout << "Wyniki zapisane do plikow\n";

  return 0;
}