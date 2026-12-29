#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct BoundRow {
    int k;
    int start_v;
    int tail_v;
};

struct CheckResult {
    bool ok;
    std::string reason;
    int64_t directed_diffs = 0;
    int64_t unordered_sums = 0;
    int span_L = -1;
    bool ordinary_ok = false;
};

static CheckResult verify_modular_golomb_ruler(
    int k,
    int v,
    const std::vector<int64_t>& marks,
    bool require_ordinary_tail
) {
    if (k < 2) {
        return {false, "k < 2"};
    }
    if (v < k * (k - 1) + 1) {
        // Pigeonhole necessary condition: k(k-1) distinct nonzero residues mod v requires v >= k(k-1)+1
        return {false, "v < k(k-1)+1 impossible by pigeonhole"};
    }
    if (static_cast<int>(marks.size()) != k) {
        return {false, "wrong cardinality: expected " + std::to_string(k) + ", got " + std::to_string(marks.size())};
    }

    // Domain and distinctness check
    std::vector<uint8_t> mark_seen(static_cast<size_t>(v), 0);
    int64_t min_mark = marks[0];
    int64_t max_mark = marks[0];
    for (int i = 0; i < k; ++i) {
        int64_t a = marks[i];
        if (a < 0 || a >= v) {
            return {false, "mark out of canonical range [0, v-1]: " + std::to_string(a) + " for v=" + std::to_string(v)};
        }
        if (mark_seen[static_cast<size_t>(a)]) {
            return {false, "duplicate mark: " + std::to_string(a)};
        }
        mark_seen[static_cast<size_t>(a)] = 1;
        if (a < min_mark) min_mark = a;
        if (a > max_mark) max_mark = a;
    }

    // Check 1: All k(k-1) ordered nonzero differences (a_i - a_j) mod v strictly distinct and nonzero
    std::vector<uint8_t> diff_seen(static_cast<size_t>(v), 0);
    int64_t diff_count = 0;
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < k; ++j) {
            if (i == j) continue;
            int64_t d = (marks[i] - marks[j]) % v;
            if (d < 0) d += v;
            if (d == 0) {
                return {false, "zero difference between distinct indices"};
            }
            if (diff_seen[static_cast<size_t>(d)]) {
                return {false, "duplicate ordered difference mod v: d=" + std::to_string(d)};
            }
            diff_seen[static_cast<size_t>(d)] = 1;
            ++diff_count;
        }
    }
    if (diff_count != static_cast<int64_t>(k) * (k - 1)) {
        return {false, "internal count mismatch for ordered differences"};
    }

    // Check 2 (Independent algebraic cross-check): All k(k+1)/2 unordered sums (a_i + a_j) mod v (i <= j) strictly distinct
    std::vector<uint8_t> sum_seen(static_cast<size_t>(v), 0);
    int64_t sum_count = 0;
    for (int i = 0; i < k; ++i) {
        for (int j = i; j < k; ++j) {
            int64_t s = (marks[i] + marks[j]) % v;
            if (s < 0) s += v;
            if (sum_seen[static_cast<size_t>(s)]) {
                return {false, "duplicate unordered sum (with diagonal) mod v: s=" + std::to_string(s)};
            }
            sum_seen[static_cast<size_t>(s)] = 1;
            ++sum_count;
        }
    }
    if (sum_count != static_cast<int64_t>(k) * (k + 1) / 2) {
        return {false, "internal count mismatch for unordered sums"};
    }

    int span_L = static_cast<int>(max_mark - min_mark);
    bool ordinary_ok = false;

    if (require_ordinary_tail) {
        // Must be a valid ordinary Golomb ruler in Z AND satisfy 2*L < v (i.e., 2*L + 1 <= v)
        if (2 * static_cast<int64_t>(span_L) >= v) {
            return {false, "tail span violation: 2*L=" + std::to_string(2 * span_L) + " >= v=" + std::to_string(v)};
        }
        std::vector<uint8_t> ord_seen(static_cast<size_t>(span_L + 1), 0);
        for (int i = 0; i < k; ++i) {
            for (int j = i + 1; j < k; ++j) {
                int64_t d = marks[j] - marks[i];
                if (d < 0) d = -d;
                if (d == 0 || d > span_L) {
                    return {false, "invalid ordinary difference"};
                }
                if (ord_seen[static_cast<size_t>(d)]) {
                    return {false, "duplicate ordinary difference: " + std::to_string(d)};
                }
                ord_seen[static_cast<size_t>(d)] = 1;
            }
        }
        ordinary_ok = true;
    }

    return {true, "OK", diff_count, sum_count, span_L, ordinary_ok};
}

static CheckResult verify_interval_coverage(
    const std::vector<BoundRow>& bounds,
    const std::map<std::pair<int, int>, std::vector<int64_t>>& witnesses,
    std::vector<std::string>* tail_report = nullptr,
    int* exact_zero_slack_tails_out = nullptr
) {
    int64_t total_expected = 0;
    int64_t total_directed = 0;
    int64_t total_sums = 0;
    int exact_zero_slack_tails = 0;

    std::set<std::pair<int, int>> expected_keys;
    for (const auto& b : bounds) {
        if (b.tail_v < b.start_v) {
            return {false, "invalid interval tail < start for k=" + std::to_string(b.k)};
        }
        for (int v = b.start_v; v <= b.tail_v; ++v) {
            auto key = std::make_pair(b.k, v);
            expected_keys.insert(key);
            ++total_expected;
            auto it = witnesses.find(key);
            if (it == witnesses.end()) {
                return {false, "MISSING WITNESS GAP for k=" + std::to_string(b.k) + " v=" + std::to_string(v)};
            }
            bool is_tail = (v == b.tail_v);
            auto res = verify_modular_golomb_ruler(b.k, v, it->second, is_tail);
            if (!res.ok) {
                return {false, "INVALID WITNESS k=" + std::to_string(b.k) + " v=" + std::to_string(v) + ": " + res.reason};
            }
            total_directed += res.directed_diffs;
            total_sums += res.unordered_sums;
            if (is_tail) {
                int slack = b.tail_v - (2 * res.span_L + 1);
                if (slack == 0) {
                    ++exact_zero_slack_tails;
                }
                if (tail_report) {
                    std::ostringstream oss;
                    oss << "k=" << b.k << " start=" << b.start_v << " tail=" << b.tail_v
                        << " span_L=" << res.span_L << " 2L+1=" << (2 * res.span_L + 1)
                        << " slack=" << slack;
                    tail_report->push_back(oss.str());
                }
            }
        }
    }

    if (static_cast<int64_t>(witnesses.size()) != total_expected) {
        return {false, "witness map size mismatch: expected " + std::to_string(total_expected) +
                           ", got " + std::to_string(witnesses.size())};
    }
    if (exact_zero_slack_tails_out) {
        *exact_zero_slack_tails_out = exact_zero_slack_tails;
    }
    return {true, "ALL_COVERED", total_directed, total_sums, 0, true};
}

static bool run_negative_controls() {
    std::cout << "=== HOSTILE NEGATIVE CONTROLS (8 TESTS) ===\n";
    int passed = 0;

    // Control 1: Duplicate mark (valid k=4 size, duplicate mark 1)
    {
        auto r = verify_modular_golomb_ruler(4, 15, {0, 1, 1, 4}, false);
        bool ok = !r.ok;
        std::cout << "[NC1 duplicate mark] " << (ok ? "PASS (rejected)" : "FAIL") << " -> " << r.reason << "\n";
        passed += ok;
    }

    // Control 2: Wrap-around difference collision mod v with v >= k(k-1)+1
    // {0, 1, 4, 9} is a valid ordinary Golomb ruler (diffs 1,3,4,5,8,9), v=14 >= 13:
    // 9 - 0 = 9 and 4 - 9 = -5 = 9 (mod 14) -> pure wrap-around collision.
    {
        auto r = verify_modular_golomb_ruler(4, 14, {0, 1, 4, 9}, false);
        bool ok = !r.ok && r.reason.find("duplicate ordered difference") != std::string::npos;
        std::cout << "[NC2 wrap-around diff collision mod v] " << (ok ? "PASS (rejected)" : "FAIL") << " -> " << r.reason << "\n";
        passed += ok;
    }

    // Control 3: Pure antipodal / diagonal difference v/2 in even modulus v >= k(k-1)+1
    // {0, 1, 3, 7} is a valid ordinary Golomb ruler (diffs 1,2,3,4,6,7), v=14 >= 13:
    // No d1 + d2 = 14 for distinct d1, d2 in {1,2,3,4,6,7}; only 7 == 14 - 7 (pure antipodal collision).
    {
        auto r = verify_modular_golomb_ruler(4, 14, {0, 1, 3, 7}, false);
        bool ok = !r.ok && r.reason.find("duplicate ordered difference mod v: d=7") != std::string::npos;
        std::cout << "[NC3 pure antipodal v/2 self-collision] " << (ok ? "PASS (rejected)" : "FAIL") << " -> " << r.reason << "\n";
        passed += ok;
    }

    // Control 4: Off-by-one gap in covered moduli [start, tail]
    {
        std::vector<BoundRow> b = {{3, 7, 9}};
        std::map<std::pair<int, int>, std::vector<int64_t>> w;
        w[{3, 7}] = {0, 1, 3};
        // Intentionally omit {3, 8}
        w[{3, 9}] = {0, 1, 3};
        auto r = verify_interval_coverage(b, w);
        bool ok = !r.ok;
        std::cout << "[NC4 off-by-one modulus gap] " << (ok ? "PASS (rejected)" : "FAIL") << " -> " << r.reason << "\n";
        passed += ok;
    }

    // Control 5: Wrong order k-1
    {
        auto r = verify_modular_golomb_ruler(4, 13, {0, 1, 3}, false);
        bool ok = !r.ok;
        std::cout << "[NC5 wrong order k-1] " << (ok ? "PASS (rejected)" : "FAIL") << " -> " << r.reason << "\n";
        passed += ok;
    }

    // Control 6: Out-of-range mark (mark >= v congruent to 0 mod v)
    {
        auto r = verify_modular_golomb_ruler(4, 13, {0, 1, 3, 13}, false);
        bool ok = !r.ok;
        std::cout << "[NC6 mark >= v / zero diff] " << (ok ? "PASS (rejected)" : "FAIL") << " -> " << r.reason << "\n";
        passed += ok;
    }

    // Control 7: Tail span violation
    // {0, 1, 3, 9} is a valid modular ruler at v=13 (Singer difference set for q=3),
    // but its span is L=9 so 2*L=18 >= 13 and it cannot certify all larger moduli.
    {
        auto r_mod = verify_modular_golomb_ruler(4, 13, {0, 1, 3, 9}, false);
        auto r_tail = verify_modular_golomb_ruler(4, 13, {0, 1, 3, 9}, true);
        bool ok = r_mod.ok && !r_tail.ok;
        std::cout << "[NC7 valid modular ruler fails tail 2L<v] " << (ok ? "PASS (mod OK, tail rejected)" : "FAIL")
                  << " -> " << r_tail.reason << "\n";
        passed += ok;
    }

    // Control 8: Duplicate ordinary difference rejected while tight 2L + 1 = v boundary accepted
    // {0, 1, 4, 7} repeats difference 3 (rejected at v=20);
    // {0, 1, 4, 6} has L=6 and 2*6 + 1 = 13 (accepted as tight tail at v=13).
    {
        auto r_dup_ord = verify_modular_golomb_ruler(4, 20, {0, 1, 4, 7}, true);
        auto r_tight_ok = verify_modular_golomb_ruler(4, 13, {0, 1, 4, 6}, true);
        bool ok = !r_dup_ord.ok && r_tight_ok.ok;
        std::cout << "[NC8 duplicate ordinary diff + tight 2L+1=v] " << (ok ? "PASS (dup rejected, tight accepted)" : "FAIL")
                  << " -> " << r_dup_ord.reason << "\n";
        passed += ok;
    }

    std::cout << "Negative controls passed: " << passed << "/8\n";
    return passed == 8;
}

static void print_usage(const char* prog) {
    std::cerr << "Usage:\n"
              << "  " << prog << " <bounds.txt> <witnesses.txt>\n"
              << "  " << prog << "                    (defaults to data/bounds.txt witnesses/witnesses.txt)\n";
}

int main(int argc, char** argv) {
    std::string bounds_path = "data/bounds.txt";
    std::string witnesses_path = "witnesses/witnesses.txt";

    if (argc == 1) {
        // Use repository-relative defaults
    } else if (argc == 2) {
        std::string arg1 = argv[1];
        if (arg1 == "-h" || arg1 == "--help") {
            print_usage(argv[0]);
            return 0;
        }
        // Single directory argument fallback
        bounds_path = arg1 + "/bounds.txt";
        witnesses_path = arg1 + "/witnesses.txt";
    } else if (argc == 3) {
        bounds_path = argv[1];
        witnesses_path = argv[2];
    } else {
        print_usage(argv[0]);
        return 2;
    }

    if (!run_negative_controls()) {
        std::cerr << "NEGATIVE CONTROLS FAILED!\n";
        return 1;
    }

    // 1. Load bounds file
    std::vector<BoundRow> bounds;
    {
        std::ifstream bf(bounds_path);
        if (!bf) {
            std::cerr << "Failed to open bounds file: " << bounds_path << "\n";
            return 1;
        }
        int k, s, t;
        while (bf >> k >> s >> t) {
            bounds.push_back({k, s, t});
        }
    }
    if (bounds.empty()) {
        std::cerr << "Bounds file is empty: " << bounds_path << "\n";
        return 1;
    }
    std::cout << "\nLoaded bounds rows: " << bounds.size() << " (" << bounds_path << ")\n";

    // 2. Load witnesses file strictly (detect duplicate (k, v) keys and malformed lines)
    std::map<std::pair<int, int>, std::vector<int64_t>> witnesses;
    int64_t raw_lines = 0;
    {
        std::ifstream wf(witnesses_path);
        if (!wf) {
            std::cerr << "Failed to open witnesses file: " << witnesses_path << "\n";
            return 1;
        }
        std::string line;
        while (std::getline(wf, line)) {
            if (line.empty()) continue;
            ++raw_lines;
            std::istringstream iss(line);
            int k = 0, v = 0;
            if (!(iss >> k >> v)) {
                std::cerr << "Malformed line " << raw_lines << " in " << witnesses_path << "\n";
                return 1;
            }
            std::vector<int64_t> marks;
            int64_t x;
            while (iss >> x) marks.push_back(x);
            auto key = std::make_pair(k, v);
            if (witnesses.count(key)) {
                std::cerr << "DUPLICATE (k, v) in " << witnesses_path << ": (" << k << ", " << v << ")\n";
                return 1;
            }
            witnesses.emplace(key, std::move(marks));
        }
    }
    std::cout << "Loaded witness lines: " << raw_lines << " (unique keys: " << witnesses.size() << ")\n";

    // 3. Exhaustive verification of all thresholds, finite witnesses, and infinite tail certificates
    std::vector<std::string> tail_report;
    int exact_zero_slack_tails = 0;
    auto res = verify_interval_coverage(bounds, witnesses, &tail_report, &exact_zero_slack_tails);
    if (!res.ok) {
        std::cerr << "EXHAUSTIVE VERIFICATION FAILED: " << res.reason << "\n";
        return 1;
    }

    int64_t finite_count = static_cast<int64_t>(witnesses.size()) - static_cast<int64_t>(bounds.size());
    std::cout << "\n=== EXHAUSTIVE CLEAN-ROOM VERIFICATION PASSED ===\n";
    std::cout << "Orders verified: " << bounds.size() << "\n";
    std::cout << "Total witnesses verified: " << witnesses.size()
              << " (" << finite_count << " finite + " << bounds.size() << " tails)\n";
    std::cout << "Total ordered nonzero differences checked: " << res.directed_diffs << " (0 collisions)\n";
    std::cout << "Total unordered sums (with diagonal) checked: " << res.unordered_sums << " (0 collisions)\n";
    std::cout << "Uncovered integer modulus gaps: 0\n";
    std::cout << "Exact 2L + 1 = tail (slack = 0) ordinary Golomb tails: "
              << exact_zero_slack_tails << "/" << bounds.size() << "\n";
    std::cout << "\n--- INFINITE TAIL CERTIFICATES (ALL " << bounds.size() << " ORDERS) ---\n";
    for (const auto& s : tail_report) {
        std::cout << s << "\n";
    }

    return 0;
}
