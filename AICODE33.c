
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define POP 6
#define GEN 5

struct Chromosome {
    float lr;
    int layers, neurons, batch;
    float fitness;
};

// Fitness function
void fitness(struct Chromosome *c) {
    c->fitness = 100 - abs(c->layers - 2) * 5
                     - abs(c->neurons - 32) * 0.2
                     - abs(c->batch - 32) * 0.1
                     - abs((int)(c->lr * 100) - 1) * 2;
}

// Generate random chromosome
struct Chromosome randomChromosome() {
    struct Chromosome c;

    c.lr = (rand() % 10 + 1) / 100.0;
    c.layers = rand() % 4 + 1;
    c.neurons = (rand() % 8 + 1) * 8;
    c.batch = (rand() % 8 + 1) * 8;

    fitness(&c);
    return c;
}

int main() {
    struct Chromosome pop[POP], child;
    int i, g, best;

    srand(time(0));

    // Initial population
    for(i = 0; i < POP; i++)
        pop[i] = randomChromosome();

    // Generations
    for(g = 0; g < GEN; g++) {

        best = 0;
        printf("\nGeneration %d\n", g + 1);

        // Selection
        for(i = 0; i < POP; i++) {
            fitness(&pop[i]);

            printf("LR=%.2f Layers=%d Neurons=%d Batch=%d Fitness=%.2f\n",
                pop[i].lr, pop[i].layers,
                pop[i].neurons, pop[i].batch,
                pop[i].fitness);

            if(pop[i].fitness > pop[best].fitness)
                best = i;
        }

        // Select best parent
        child = pop[best];

        // Crossover
        i = rand() % POP;
        child.neurons = pop[i].neurons;
        child.batch = pop[i].batch;

        // Mutation
        if(rand() % 2)
            child.lr = (rand() % 10 + 1) / 100.0;

        if(rand() % 2)
            child.layers = rand() % 4 + 1;

        fitness(&child);

        // Replace worst chromosome
        pop[best] = child;
    }

    // Find best chromosome
    best = 0;

    for(i = 0; i < POP; i++) {
        fitness(&pop[i]);
        if(pop[i].fitness > pop[best].fitness)
            best = i;
    }

    printf("\nBest Hyperparameters:\n");
    printf("Learning Rate: %.2f\n", pop[best].lr);
    printf("Hidden Layers: %d\n", pop[best].layers);
    printf("Neurons: %d\n", pop[best].neurons);
    printf("Batch Size: %d\n", pop[best].batch);
    printf("Validation Accuracy: %.2f%%\n", pop[best].fitness);

    return 0;
}
