#include <bits/stdc++.h>
#include "../test-function/test_function.h"

using namespace std;

const int POPULATION_SIZE = 100;
const int MAX_GENERATIONS = 1000;
const double MUTATION_RATE = 0.01;
const double CROSSOVER_RATE = 0.7;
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

void differential_evolution(double (*func)(const vector<double> &), double F, double CR, const string &output_file)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(LOWER_BOUND, UPPER_BOUND);
    uniform_real_distribution<> crossover_dis(0.0, 1.0);
    uniform_int_distribution<int> p_dis(0, POPULATION_SIZE - 1);

    vector<Individual> population;
    for (int i = 0; i < POPULATION_SIZE; ++i)
    {
        vector<double> x(10);
        for (double &xi : x)
            xi = dis(gen);
        population.emplace_back(func, x);
    }

    ofstream ofs(output_file);
    ofs.clear();
    ofs << "Generation,BestFitness\n";

    for (int generation = 0; generation < MAX_GENERATIONS; ++generation)
    {
        for (int i = 0; i < POPULATION_SIZE; ++i)
        {
            int a, b, c;
            do
            {
                a = p_dis(gen);
            } while (a == i);
            do
            {
                b = p_dis(gen);
            } while (b == i || b == a);
            do
            {
                c = p_dis(gen);
            } while (c == i || c == a || c == b);

            vector<double> trial_vector(10);
            for (int j = 0; j < 10; ++j)
            {
                if (crossover_dis(gen) < CR)
                    trial_vector[j] = population[a].x[j] + F * (population[b].x[j] - population[c].x[j]);
                else
                    trial_vector[j] = population[i].x[j];

                trial_vector[j] = min(max(trial_vector[j], LOWER_BOUND), UPPER_BOUND);
            }

            Individual trial_individual(func, trial_vector);
            if (trial_individual.fitness < population[i].fitness)
                population[i] = trial_individual;
        }

        double best_fitness = population[0].fitness;
        for (const auto &ind : population)
            best_fitness = min(best_fitness, ind.fitness);

        ofs << generation << "," << best_fitness << "\n";
    }
    ofs.close();
}

void run_experiments(double F, double CR)
{
    int num_experiments = 30;

    for (int exp = 0; exp < num_experiments; ++exp)
    {
        int f = int(F * 10), cr = int(CR * 10);
        string folder_name = to_string(f / 10) + "." + to_string(f % 10) + "_" + to_string(cr / 10) + "." + to_string(cr % 10);
        string output_file = "../results/differential-evolution/" + folder_name + "/exp_" + to_string(exp) + ".csv";
        differential_evolution(ackley_function, F, CR, output_file);
    }
}

int main()
{
    vector<pair<double, double>> parameters = {
        {0.8, 0.1},
        {0.8, 0.5},
        {0.8, 0.9},
        {0.5, 0.9},
        {1.2, 0.9}};

    for (const auto &[F, CR] : parameters)
        run_experiments(F, CR);

    return 0;
}