#include <iostream>
#include <vector>
#include <set>


struct Term {
  int bits;
  int mask;
  bool used;

  bool operator<(const Term& other) const {
    if (bits != other.bits) return bits < other.bits;
    return mask < other.mask;
  }
};


void printTerm(Term term) {
  int digit = 4;
  const char a = 'A';
  for (int i=0; i<digit; i++) {
    if (((term.mask >> i) & 1) == 0) {
      std::cout << (char)(a+i);
      if (((term.bits >> i) & 1) == 0) {
        std::cout << "'";
      }
    }
  }
  std::cout << "\n";
}


int bitcomp(Term a, Term b) {
  if (a.mask != b.mask) return -1;
  int flag = (a.bits & ~a.mask) ^ (b.bits & ~b.mask);
  if (__builtin_popcount(flag) != 1) return -1;
  return (flag | a.mask);
}


void compress(std::set<Term>& necessary, std::vector<Term> binaries) {
  std::vector<Term> newBinaries;
  int size = binaries.size();
  for (int i=0; i<size; i++) {
    Term x = binaries[i];
    for (int j=i+1; j<size; j++) {
      Term y = binaries[j];
      int mask = bitcomp(x, y);
      if (mask != -1) {
        binaries[i].used = true;
        binaries[j].used = true;
        Term compressedTerm = { x.bits, mask, false };
        newBinaries.push_back(compressedTerm);
     }
    }
  }
  for (int i=0; i<size; i++) {
    if (!binaries[i].used) necessary.insert(binaries[i]);
  }
  if (newBinaries.size() != 0) compress(necessary, newBinaries);
}


int main(int argc, char** argv) {
  // 入力は0110 0111 みたいな感じで、それぞれの桁にABCD..が対応している形にする
  // 2進数で、ソートされているものとする
  // 出力は、候補となる主項の一覧
  // todo 入力により無限ループになる問題修正
  // todo 桁数を可変に
  // todo 表を作成する
  std::vector<Term> binaries;
  std::set<Term> necessary;
  for (int i=1; i<argc; i++) {
    Term term = Term { std::stoi(argv[i], nullptr, 2), 0b0, false };
    binaries.push_back(term);
  }
  compress(necessary, binaries);
  for (auto ite = necessary.begin(); ite != necessary.end(); ite++) {
      printTerm(*ite);
      // std::cout << std::bitset<4>(ite->bits) << " " << std::bitset<4>(ite->mask) << ", ";
  }
}