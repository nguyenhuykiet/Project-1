#include <bits/stdc++.h>
#include "../test-function/test_function.h"

using namespace std;

const int MAX_GENERATIONS = 1000;
const double LOWER_BOUND = -32.768;
const double UPPER_BOUND = 32.768;

struct Individual
{
    vector<double> x;
    double fitness;

    Individual(double (*func)(const vector<double> &), vector<double> x_val) : x(x_val)
    {
        fitness = func(x);
    }
};

void genetic_algorithm(double (*func)(const vector<double> &), int population_size, double crossover_rate, double mutation_rate, const string &filename)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(LOWER_BOUND, UPPER_BOUND);
    uniform_real_distribution<> crossover_dis(0.0, 1.0);
    uniform_real_distribution<> mutation_dis(0.0, 1.0);
    uniform_int_distribution<int> p_dis(0, population_size - 1);

    vector<Individual> population;
    for (int i = 0; i < population_size; ++i)
    {
        vector<double> x(10);
        for (double &xi : x)
            xi = dis(gen);
        population.emplace_back(func, x);
    }

    ofstream ofs(filename);
    ofs.clear();
    ofs << "Generation,BestFitness\n";

    for (int generation = 0; generation < MAX_GENERATIONS; ++generation)
    {
        // Selection (Tournament Selection)
        vector<Individual> new_population;
        while (new_population.size() < population_size)
        {
            int i1 = p_dis(gen);
            int i2 = p_dis(gen);
            const Individual &parent1 = (population[i1].fitness < population[i2].fitness) ? population[i1] : population[i2];

            i1 = p_dis(gen);
            i2 = p_dis(gen);
            const Individual &parent2 = (population[i1].fitness < population[i2].fitness) ? population[i1] : population[i2];

            // Crossover
            vector<double> child_x(10);
            for (int j = 0; j < 10; ++j)
            {
                if (crossover_dis(gen) < crossover_rate)
                    child_x[j] = parent1.x[j];
                else
                    child_x[j] = parent2.x[j];
            }

            // Mutation
            for (double &xi : child_x)
            {
                if (mutation_dis(gen) < mutation_rate)
                    xi = dis(gen);
            }

            new_population.emplace_back(func, child_x);
        }

        population = move(new_population);

        // Logging best fitness
        double best_fitness = numeric_limits<double>::max();
        for (const auto &ind : population)
        {
            if (ind.fitness < best_fitness)
                best_fitness = ind.fitness;
        }
        ofs << generation << "," << best_fitness << "\n";
    }
}

void run_experiments(int population_size, double crossover_rate, double mutation_rate)
{
    int num_experiments = 30;

    vector<string> folder_names = {"20_0.8_0.01", "100_0.3_0.01", "100_0.8_0.1", "100_0.8_0.01", "100_0.8_0.001"};

    for (string folder_name : folder_names)
        for (int exp = 0; exp < num_experiments; ++exp)
        {
            string output_file = "../results/genetic-algorithm/" + folder_name + "/exp_" + to_string(exp) + ".csv";
            genetic_algorithm(ackley_function, population_size, crossover_rate, mutation_rate, output_file);
        }
}

int main()
{
    vector<pair<int, pair<double, double>>> parameters = {
        {20, {0.8, 0.01}},
        {100, {0.3, 0.01}},
        {100, {0.8, 0.1}},
        {100, {0.8, 0.01}},
        {100, {0.8, 0.001}},
    };

    for (const auto &[pop_size, rates] : parameters)
    {
        const auto &[crossover_rate, mutation_rate] = rates;
        run_experiments(pop_size, crossover_rate, mutation_rate);
    }
}