#include <bits/stdc++.h>
using namespace std;

constexpr int32_t MUTATION_LIMIT = 1e6;
static vector<double> job_times;
static vector<double> proc_coef;

static void generate_random_generation(mt19937_64& generator, vector<uint32_t>& result, const size_t n) {
    std::uniform_int_distribution<uint32_t> dist(0, n - 1);

    for (uint32_t& num : result) {
        num = dist(generator);
    }
}

static double calculate_time(const vector<uint32_t>& generation) {
    double time = 0.0;
    for (size_t i = 0; i < generation.size(); ++i) {
        time += proc_coef[generation[i]] * job_times[i];
    }

    return time;
}

int main() {
    random_device rd;
    mt19937_64 gen(rd());
    filesystem::path test_folder_path = "data/";
    for (const auto& entry : filesystem::directory_iterator(test_folder_path)) {
        if (not entry.is_regular_file()) continue;
        FILE* file = std::fopen(entry.path().string().c_str(), "r");
        if (not file) continue;

        size_t NO_JOBS, NO_PROC, MAX_NEW_GENERATIONS;
        fscanf(file, "%zu %zu %zu", &NO_JOBS, &NO_PROC, &MAX_NEW_GENERATIONS);
        job_times.assign(NO_JOBS, 0);
        proc_coef.assign(NO_PROC, 1.0);

        for (size_t i = 0; i < NO_PROC; ++i) {
            fscanf(file, " %lf", &proc_coef[i]);
        }

        for (size_t i = 0; i < NO_JOBS; ++i) {
            fscanf(file, " %lf", &job_times[i]);
        }

        fclose(file);
        double shortest_time = numeric_limits<double>::max();
        for (size_t i = 0; i < MAX_NEW_GENERATIONS; ++i) {
            vector<uint32_t> curr_generation = vector<uint32_t>(NO_JOBS, 0);
            generate_random_generation(gen, curr_generation, NO_PROC);
            double curr_time = calculate_time(curr_generation);

            for (size_t mut = 0; mut < MUTATION_LIMIT * NO_JOBS; ++mut) {
                size_t mutation = gen() % NO_JOBS;
                uint32_t new_proc = gen() % NO_PROC;
                if (curr_generation[mutation] != new_proc) {
                    const double new_time = curr_time + proc_coef[new_proc] * job_times[mutation] 
                        - proc_coef[curr_generation[mutation]] * job_times[mutation];
                    if (new_time <= curr_time) {
                        curr_time = new_time;
                        curr_generation[mutation] = new_proc;
                    }
                }
            }

            shortest_time = min(shortest_time, curr_time);
        }

        printf("shortest found time for %s: %.2lf\n", entry.path().string().c_str(), shortest_time);
    }
}

