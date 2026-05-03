#include <iostream>
#include <bitset>

struct Term {
  int bits;
  int mask;
};

int bitcomp(Term a, Term b) {
  // todo: ignore masked
  int mask = a.bits ^ b.bits;
  if (__builtin_popcount(mask) != 1) {
    return -1;
  }
  return mask;
}

void compress(char **binaries, int n) {

  for (int i=0; i<n; i++) {
    int xbits = std::stoi(binaries[i], nullptr, 2);
    Term x = Term { xbits, 0b0 };
    for (int j=i+1; j<n; j++) {
      int ybits = std::stoi(binaries[j], nullptr, 2);
      Term y = Term { ybits, 0b0 };
      int mask = bitcomp(x, y);
      if (mask != -1) {
        Term compressedTerm = { x.bits, mask };
        std::cout << "x:" << binaries[i] << "\n";
        std::cout << "y:" << binaries[j] << "\n";
        std::cout << "c:" << std::bitset<4>(compressedTerm.bits) << "\n";
        std::cout << "m:" << std::bitset<4>(compressedTerm.mask) << "\n\n";
      }
    }
  }

}

int main(int argc, char** argv) {
  // 入力は0110 0111 みたいな感じで、それぞれの桁にABCD..が対応している形にする
  // 2進数で、ソートされているものとする

  for (int i=1; i<argc; i++) {
    int x = std::stoi(argv[i], nullptr, 2);
  }

  compress(argv+1, argc-1);
}
