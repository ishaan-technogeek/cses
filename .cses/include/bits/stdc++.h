// Fallback <bits/stdc++.h> for compilers that don't ship it (Apple Clang / libc++).
//
// CSES runs GCC, where <bits/stdc++.h> is a real libstdc++ header. macOS's default
// `g++` is Apple Clang, which has no such header, so solutions written in the normal
// CSES style wouldn't compile locally. This shim lets them compile unmodified, so the
// same file is submittable to the judge verbatim.
//
// The `run` script adds `-I .cses/include` ONLY when the detected compiler is Clang;
// with real GCC (brew install gcc -> g++-16) the genuine header is used instead.

#pragma once

#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cctype>
#include <chrono>
#include <climits>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
