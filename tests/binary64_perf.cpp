#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <random>
#include <vector>
#include <string>
#include <blocc/binary64.h>

int main()
{
  const size_t N = 10000;
  const int ITERATIONS = 100; // loop for 1M
  double total_calls = static_cast<double> (N) * ITERATIONS;
  unsigned errcnt = 0;

  std::cout << "\n==================== DECIMAL ====================\n";

  std::vector<double> data_dbl(N);

  // generate data
  std::mt19937_64 rng(42);
  std::uniform_real_distribution<double> dist_norm(-1000.0, 1000.0);
  std::uniform_int_distribution<int> dist_exp(-25, 25);

  for (size_t i = 0; i < N; ++i)
  {
    if (i % 3 == 0)
    {
      // short decimal (i.e 8.142)
      data_dbl[i] = std::round(dist_norm(rng) * 1000.0) / 1000.0;
    }
    else if (i % 3 == 1)
    {
      // full precision (16-17 digits)
      data_dbl[i] = dist_norm(rng);
    }
    else
    {
      // very large or very small decimal (scientific notation)
      data_dbl[i] = dist_norm(rng) * std::pow(10.0, dist_exp(rng));
    }
  }

  char buffer[32];
  volatile size_t sink = 0; // prevents compiler optimization

  // cache warm-up
  for (double v : data_dbl)
  {
    char* end = bloc::double_to_chars(v, buffer);
    sink += (end - buffer);
  }

  std::cout << "Benchmark Dragonbox for " << static_cast<long long> (total_calls) << " conversions ...\n";

  // bench 1 : snprintf("%.15g")
  auto start_snprintf = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (size_t i = 0; i < N; ++i)
    {
      int len = std::snprintf(buffer, sizeof (buffer), "%.15g", data_dbl[i]);
      sink += len;
    }
  }
  auto end_snprintf = std::chrono::high_resolution_clock::now();

  // bench 2 : Dragonbox
  auto start_dragon = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (size_t i = 0; i < N; ++i)
    {
      char* end = bloc::double_to_chars(data_dbl[i], buffer);
      sink += (end - buffer);
    }
  }
  auto end_dragon = std::chrono::high_resolution_clock::now();

  // summaries
  double ns_snprintf = std::chrono::duration<double, std::nano>(end_snprintf - start_snprintf).count() / total_calls;
  double ns_dragon = std::chrono::duration<double, std::nano>(end_dragon - start_dragon).count() / total_calls;

  std::cout << "  snprintf(\"%.15g\") : " << ns_snprintf << " ns/exec\n";
  std::cout << "  Dragonbox C++11   : " << ns_dragon << " ns/exec\n";
  std::cout << "  Speed ratio       : " << (ns_snprintf / ns_dragon) << "x\n";


  // generate data
  std::vector<std::string> data_dbl_str(N);
  for (int iter = 0; iter < N; ++iter)
  {
    char* end = bloc::double_to_chars(data_dbl[iter], buffer);
    data_dbl_str[iter].assign(buffer);
  }

  // cache warm-up
  for (double v : data_dbl)
  {
    char* end = bloc::format_double(v, buffer, 24, 6);
    sink += (end - buffer);
  }
  sink = 0; // reset sink

  // bench 3 : snprintf("%24.6f")
  auto start_snprintf2 = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (size_t i = 0; i < N; ++i)
    {
      int len = std::snprintf(buffer, sizeof (buffer), "%24.6f", data_dbl[i]);
      sink += len;
    }
  }
  auto end_snprintf2 = std::chrono::high_resolution_clock::now();

  // bench 4 : Dragonbox
  auto start_dragon2 = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (size_t i = 0; i < N; ++i)
    {
      char* end = bloc::format_double(data_dbl[i], buffer, 24, 6);
      sink += (end - buffer);
    }
  }
  auto end_dragon2 = std::chrono::high_resolution_clock::now();

  // summaries
  double ns_snprintf2 = std::chrono::duration<double, std::nano>(end_snprintf2 - start_snprintf2).count() / total_calls;
  double ns_dragon2 = std::chrono::duration<double, std::nano>(end_dragon2 - start_dragon2).count() / total_calls;

  std::cout << "  snprintf(\"%24.6f\"): " << ns_snprintf2 << " ns/exec\n";
  std::cout << "  Dragonbox Format  : " << ns_dragon2 << " ns/exec\n";
  std::cout << "  Speed ratio       : " << (ns_snprintf2 / ns_dragon2) << "x\n";

  // cache warm-up
  for (const std::string& v : data_dbl_str)
  {
    double val = 0.0;
    bool ret = bloc::chars_to_double(v.data(), v.data() + v.size(), val);
    sink += (ret ? 1 : 0);
  }

  sink = 0; // reset sink

  std::cout << "Benchmark FastFloat for " << static_cast<long long> (total_calls) << " conversions ...\n";

  // bench 1 : std::stod()
  auto start_stod = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (const std::string& v : data_dbl_str)
    {
      double d = std::stod(v);
      sink += v.size();
    }
  }
  auto end_stod = std::chrono::high_resolution_clock::now();

  // bench 2 : fast_float
  auto start_float = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (const std::string& v : data_dbl_str)
    {
      double val = 0.0;
      bool ret = bloc::chars_to_double(v.data(), v.data() + v.size(), val);
      sink += v.size();
    }
  }
  auto end_float = std::chrono::high_resolution_clock::now();

  // summaries
  double ns_stod = std::chrono::duration<double, std::nano>(end_stod - start_stod).count() / total_calls;
  double ns_float = std::chrono::duration<double, std::nano>(end_float - start_float).count() / total_calls;

  std::cout << "  std::stod(string) : " << ns_stod << " ns/exec\n";
  std::cout << "  FastFloat C++11   : " << ns_float << " ns/exec\n";
  std::cout << "  Speed ratio       : " << (ns_stod / ns_float) << "x\n";

  // sanity check : Drogonbox/FastFloat
  std::cout << "Sanity check ...\n";
  errcnt = 0;
  for (int i = 0; i < N; ++i)
  {
    double val;
    bool ret = bloc::chars_to_double(data_dbl_str[i].data(), data_dbl_str[i].data() + data_dbl_str[i].size(), val);
    if (val != data_dbl[i])
    {
      std::cout << "  Invalid value: " << val << " != " << data_dbl[i] << "\n";
      errcnt += 1;
    }
  }
  std::cout << "  Error count: " << errcnt << "\n";


  std::cout << "\n==================== INTEGER ====================\n";

  std::vector<int64_t> data_int(N);
  std::uniform_int_distribution<int64_t> dist_int(INT64_MIN, INT64_MAX);

  // generate data
  for (size_t i = 0; i < N; ++i)
  {
    if (i % 3 == 0)
    {
      // short
      data_int[i] = dist_int(rng) % 100;
    }
    else if (i % 3 == 1)
    {
      // medium
      data_int[i] = dist_int(rng) % 1000000;
    }
    else
    {
      // large
      data_int[i] = dist_int(rng);
    }
  }

  // cache warm-up
  for (int64_t v : data_int)
  {
    char* end = bloc::long64_to_chars(v, buffer);
    sink += (end - buffer);
  }

  sink = 0; // reset sink

  std::cout << "Benchmark long64_to_chars for " << static_cast<long long> (total_calls) << " conversions ...\n";

  // bench 1 : snprintf("%lld")
  auto start_to_string = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (size_t i = 0; i < N; ++i)
    {
      std::string s = std::to_string(data_int[i]);
      sink += s.size();
    }
  }
  auto end_to_string = std::chrono::high_resolution_clock::now();

  // bench 2 : long64
  auto start_long64str = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (size_t i = 0; i < N; ++i)
    {
      char* end = bloc::long64_to_chars(data_int[i], buffer);
      sink += (end - buffer);
    }
  }
  auto end_long64str = std::chrono::high_resolution_clock::now();

  // bench 3 : long64
  auto start_long64str16 = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (size_t i = 0; i < N; ++i)
    {
      char* end = bloc::long64_to_chars16(data_int[i], buffer);
      sink += (end - buffer);
    }
  }
  auto end_long64str16 = std::chrono::high_resolution_clock::now();

  // summaries
  double ns_to_string = std::chrono::duration<double, std::nano>(end_to_string - start_to_string).count() / total_calls;
  double ns_long64str = std::chrono::duration<double, std::nano>(end_long64str - start_long64str).count() / total_calls;
  double ns_long64str16 = std::chrono::duration<double, std::nano>(end_long64str16 - start_long64str16).count() / total_calls;

  std::cout << "  std::to_string(LL): " << ns_to_string << " ns/exec\n";
  std::cout << "  long64_to_chars   : " << ns_long64str << " ns/exec\n";
  std::cout << "  long64_to_chars16 : " << ns_long64str16 << " ns/exec\n";
  std::cout << "  Speed ratio       : " << (ns_to_string / ns_long64str) << "x\n";

  // generate data
  std::vector<std::string> data_int_str(N);
  for (int i = 0; i < N; ++i)
  {
    char* end = bloc::long64_to_chars(data_int[i], buffer);
    data_int_str[i].assign(buffer);
  }

  std::cout << "Benchmark chars_to_long64 for " << static_cast<long long> (total_calls) << " conversions ...\n";

  sink = 0; // reset sink

  // bench 1 : std::stoll()
  auto start_stoll = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (const std::string& v : data_int_str)
    {
      int64_t l = std::stoll(v);
      sink += v.size();
    }
  }
  auto end_stoll = std::chrono::high_resolution_clock::now();

  // bench 2 : long64
  auto start_long64lld = std::chrono::high_resolution_clock::now();
  for (int iter = 0; iter < ITERATIONS; ++iter)
  {
    for (const std::string& v : data_int_str)
    {
      int64_t val = 0;
      bool ret = bloc::chars_to_long64(v.data(), v.data() + v.size(), val);
      sink += v.size();
    }
  }
  auto end_long64lld = std::chrono::high_resolution_clock::now();

  // summaries
  double ns_stoll = std::chrono::duration<double, std::nano>(end_stoll - start_stoll).count() / total_calls;
  double ns_long64lld = std::chrono::duration<double, std::nano>(end_long64lld - start_long64lld).count() / total_calls;

  std::cout << "  std::stoll(string): " << ns_stoll << " ns/exec\n";
  std::cout << "  chars_to_long64   : " << ns_long64lld << " ns/exec\n";
  std::cout << "  Speed ratio       : " << (ns_stoll / ns_long64lld) << "x\n";


  // sanity check : long64
  std::cout << "Sanity check ...\n";
  errcnt = 0;
  for (int i = 0; i < N; ++i)
  {
    int64_t val;
    bool ret = bloc::chars_to_long64(data_int_str[i].data(), data_int_str[i].data() + data_int_str[i].size(), val);
    if (val != data_int[i])
    {
      std::cout << "  Invalid value: " << val << " != " << data_int[i] << "\n";
      errcnt += 1;
    }
  }
  std::cout << "  Error count: " << errcnt << "\n";

  return 0;
}
