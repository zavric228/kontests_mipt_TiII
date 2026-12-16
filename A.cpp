#include <iostream>

const int c109 = 1000000000;

int Mx(const int& a, const int& b) { return (a > b) ? a : b; }

struct Link {
  int z;
  int h = 0;
  Link* l = nullptr;
  Link* r = nullptr;
};

void Destr(Link* z) {
  if (z == nullptr) {
    return;
  }
  Destr(z->l);
  Destr(z->r);
  delete z;
}

int LowerBound(const int& x, Link*& z) {
  if (z->h == 0) {
    return -1;
  }
  if (z->z >= x) {
    if (z->l->h == 0) {
      return z->z;
    }
    int r = LowerBound(x, z->l);
    return (r == -1) ? z->z : r;
  }
  if (z->r->h == 0) {
    return -1;
  }
  return LowerBound(x, z->r);
}

void Insert(const int& x, Link*& z) {
  if (z->h == 0) {
    z->z = x;
    z->h = 1;
    z->l = new Link;
    z->r = new Link;
    return;
  }
  if (x == z->z) {
    return;
  }
  if (z->l->h == z->r->h) {
    (x < z->z) ? Insert(x, z->l) : Insert(x, z->r);
    z->h = 1 + Mx(z->l->h, z->r->h);
    return;
  }
  if (x < z->z) {
    Insert(x, z->l);
    if (z->l->h > z->r->h) {
      Link* nz = z->l;
      Link* nzr = z;
      Link* nzrl = z->l->r;
      z = nz;
      z->r = nzr;
      z->r->l = nzrl;
      z->r->h = 1 + Mx(z->r->l->h, z->r->r->h);
    }
    z->h = 1 + Mx(z->l->h, z->r->h);
    return;
  }
  Insert(x, z->r);
  if (z->l->h < z->r->h) {
    Link* nz = z->r;
    Link* nzl = z;
    Link* nzlr = z->r->l;
    z = nz;
    z->l = nzl;
    z->l->r = nzlr;
    z->l->h = 1 + Mx(z->l->l->h, z->l->r->h);
  }
  z->h = 1 + Mx(z->l->h, z->r->h);
};

int main() {
  int q;
  std::cin >> q;
  Link* h = new Link;
  int y;
  bool pv = false;
  for (int i = 0; i < q; i++) {
    char ch;
    int x;
    std::cin >> ch >> x;
    if (ch == '?') {
      pv = true;
      y = LowerBound(x, h);
      std::cout << y << '\n';
    } else {
      if (pv) {
        x = (x + y) % c109;
      }
      Insert(x, h);
      pv = false;
    }
  }
  Destr(h);
}