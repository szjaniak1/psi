#include <bits/stdc++.h>
using namespace std;

constexpr size_t WEIGHT_SIZE = 10000;

static bitset<WEIGHT_SIZE> generate_random_generation(mt19937_64& generator, const size_t n) {
    bitset<WEIGHT_SIZE> bits;

    const size_t block_size = sizeof(mt19937_64::result_type) * CHAR_BIT;
    size_t bits_written = 0;
    while (bits_written < n) {
        uint64_t random_block = generator();
        bits |= (std::bitset<WEIGHT_SIZE>(random_block) << bits_written);
        
        bits_written += block_size;
    }
    
    return bits;
}

static double calculate_weight(bitset<WEIGHT_SIZE>& generation, vector<double>& weights) {
    double weight = 0.0;
    for (size_t i = 0; i < weights.size(); ++i) {
        if (not generation.test(i)) continue;
        weight += weights[i];
    }

    return weight;
}

int main() {
    random_device rd;
    mt19937_64 gen(rd());
    filesystem::path test_folder_path = "data/";
    for (const auto& entry : filesystem::directory_iterator(test_folder_path)) {
        if (not entry.is_regular_file()) continue;
        FILE* file = std::fopen(entry.path().string().c_str(), "r");
        if (not file) continue;

        double MAX_WEIGHT;
        size_t n, X, T;
        fscanf(file, "%zu %zu %zu %lf", &n, &X, &T, &MAX_WEIGHT);
        vector<double> weights = vector<double>(n, 0);

        for (size_t i = 0; i < n; ++i) {
            fscanf(file, " %lf", &weights[i]);
        }

        fclose(file);
        double closest_weight = 0.0;
        for (int x = 0; x < X; ++x) {
            bitset<WEIGHT_SIZE> curr_generation = generate_random_generation(gen, n);
            double curr_weight = calculate_weight(curr_generation, weights);

            for (size_t i = 0; i < T; ++i) {
                size_t mutation = gen() % n;
                if (not curr_generation.test(mutation)) {
                    const double new_weight = curr_weight + weights[mutation];
                    if (new_weight <= MAX_WEIGHT) {
                        curr_weight = new_weight;
                        curr_generation.flip(mutation);
                    }
                }
                else {
                    if (curr_weight > MAX_WEIGHT) {
                        curr_weight -= weights[mutation];
                        curr_generation.flip(mutation);
                    }
                }
            }

            if (curr_weight <= MAX_WEIGHT) {
                closest_weight = max(closest_weight, curr_weight);
            }
        }

        printf("best aproximation for %s: %.2lf\n", entry.path().string().c_str(), closest_weight);
    }
}
