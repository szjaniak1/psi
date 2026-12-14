#include <bits/stdc++.h>
using namespace std;

constexpr int32_t MUTATION_LIMIT = 1e6;
static double distances[2005][2005];

static void generate_random_generation(mt19937_64& generator, vector<uint32_t>& result, const size_t n) {
    iota(result.begin(), result.end(), 0);
    shuffle(result.begin(), result.end(), generator);
}

static double calculate_dist(const vector<uint32_t>& generation) {
    double dist = 0.0;
    for (size_t i = 1; i < generation.size(); ++i) {
        dist += distances[generation[i]][generation[i - 1]];
    }

    return dist;
}

int main() {
    random_device rd;
    mt19937_64 gen(rd());
    filesystem::path test_folder_path = "data/";
    for (const auto& entry : filesystem::directory_iterator(test_folder_path)) {
        if (not entry.is_regular_file()) continue;
        FILE* file = std::fopen(entry.path().string().c_str(), "r");
        if (not file) continue;

        size_t NO_CITIES, MAX_NEW_GENERATIONS;
        fscanf(file, "%zu %zu", &NO_CITIES, &MAX_NEW_GENERATIONS);

        size_t a, b;
        double dist;
        for (size_t i = 0; i < NO_CITIES * (NO_CITIES - 1) / 2; ++i) {
            fscanf(file, " %zu %zu %lf", &a, &b, &dist);
            distances[a][b] = dist;
            distances[b][a] = dist;
        }

        fclose(file);
        double shortest_dist = numeric_limits<double>::max();
        for (size_t i = 0; i < MAX_NEW_GENERATIONS; ++i) {
            vector<uint32_t> curr_generation = vector<uint32_t>(NO_CITIES, 0);
            generate_random_generation(gen, curr_generation, NO_CITIES);
            double curr_dist = calculate_dist(curr_generation);

            for (size_t mut = 0; mut < MUTATION_LIMIT * NO_CITIES; ++mut) {
                size_t mutation_from = gen() % NO_CITIES, mutation_to = gen() % NO_CITIES;
                if (mutation_from == mutation_to) continue;
                if (mutation_from > mutation_to) swap(mutation_to, mutation_from);

                double new_dist = curr_dist;

                if (mutation_from > 0) {
                    new_dist -= distances[curr_generation[mutation_from - 1]][curr_generation[mutation_from]];
                    new_dist += distances[curr_generation[mutation_from - 1]][curr_generation[mutation_to]];
                }
                if (mutation_to < NO_CITIES - 1) {
                    new_dist -= distances[curr_generation[mutation_to + 1]][curr_generation[mutation_to]];
                    new_dist += distances[curr_generation[mutation_to + 1]][curr_generation[mutation_from]];
                }
                if (mutation_to > mutation_from + 1) {
                    new_dist -= distances[curr_generation[mutation_from + 1]][curr_generation[mutation_from]];
                    new_dist -= distances[curr_generation[mutation_to - 1]][curr_generation[mutation_to]];
                    new_dist += distances[curr_generation[mutation_from + 1]][curr_generation[mutation_to]];
                    new_dist += distances[curr_generation[mutation_to - 1]][curr_generation[mutation_from]];
                }

                if (new_dist <= curr_dist) {
                    curr_dist = new_dist;
                    swap(curr_generation[mutation_from], curr_generation[mutation_to]);
                }
            }

            shortest_dist = min(shortest_dist, calculate_dist(curr_generation));
        }

        printf("shortest found dist for %s: %.2lf\n", entry.path().string().c_str(), shortest_dist);
    }
}


