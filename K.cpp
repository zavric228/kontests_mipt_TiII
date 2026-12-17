#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

long long PrefixSum(const std::vector<std::vector<long long>>& fnv,
                    const std::vector<std::vector<long long>>& ys, long long x,
                    long long y) {
  long long res = 0;
  for (long long i = x; i > 0; i -= i & -i) {
    long long cy =
        std::upper_bound(ys[i].begin(), ys[i].end(), y) - ys[i].begin();
    for (long long j = cy; j > 0; j -= j & -j) {
      res += fnv[i][j];
    }
  }
  return res;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);

  long long n;
  long long m;
  std::cin >> n;
  std::vector<long long> px(n + 1, 0);
  std::vector<long long> py(n + 1, 0);
  std::vector<long long> a(n + 1, 0);
  std::vector<long long> xs;
  xs.reserve(n);
  for (long long i = 1; i <= n; i++) {
    std::cin >> px[i] >> py[i] >> a[i];
    xs.push_back(px[i]);
  }
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  m = xs.size();
  std::vector<std::vector<long long>> ys(m + 1);
  for (long long i = 1; i <= n; i++) {
    long long cx =
        std::lower_bound(xs.begin(), xs.end(), px[i]) - xs.begin() + 1;
    for (long long j = cx; j <= m; j += j & -j) {
      ys[j].push_back(py[i]);
    }
  }
  std::vector<std::vector<long long>> fnv(m + 1);
  for (long long i = 1; i <= m; i++) {
    std::sort(ys[i].begin(), ys[i].end());
    ys[i].erase(std::unique(ys[i].begin(), ys[i].end()), ys[i].end());
    fnv[i].assign(ys[i].size() + 1, 0);
  }
  for (long long i = 1; i <= n; i++) {
    long long cx =
        std::lower_bound(xs.begin(), xs.end(), px[i]) - xs.begin() + 1;
    for (long long o = cx; o <= m; o += o & -o) {
      long long cy = std::lower_bound(ys[o].begin(), ys[o].end(), py[i]) -
                     ys[o].begin() + 1;
      long long sz = static_cast<long long>(fnv[o].size());
      for (long long p = cy; p < sz; p += p & -p) {
        fnv[o][p] += a[i];
      }
    }
  }

  long long q;
  std::cin >> q;
  for (long long i = 0; i < q; i++) {
    std::string zpr;
    std::cin >> zpr;
    if (zpr == "change") {
      long long x;
      long long v;
      std::cin >> x >> v;
      long long d = v - a[x];
      a[x] = v;
      long long cx =
          std::lower_bound(xs.begin(), xs.end(), px[x]) - xs.begin() + 1;
      for (long long o = cx; o <= m; o += o & -o) {
        long long cy = std::lower_bound(ys[o].begin(), ys[o].end(), py[x]) -
                       ys[o].begin() + 1;
        long long sz = static_cast<long long>(fnv[o].size());
        for (long long p = cy; p < sz; p += p & -p) {
          fnv[o][p] += d;
        }
      }
    } else {
      long long x2;
      long long y2;
      std::cin >> x2 >> y2;
      long long cx = std::upper_bound(xs.begin(), xs.end(), x2) - xs.begin();
      long long ans = PrefixSum(fnv, ys, cx, y2);
      std::cout << ans << "\n";
    }
  }
}