#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <locale.h>

#define NUM_AGENTS 1000
#define PROB_AI_EMERGING 0.8
#define PROB_PUNITIVE_AI 0.5
#define COLABORATION_LIM 0.6

struct agent
{
    float id;
    float colaboration;
    float ethical_consciousness;
    bool alive;
    bool was_punished;
};

bool must_be_punish(struct agent a);


int main()
{
    setlocale(LC_ALL, "Portuguese");
    srand(time(NULL));

    bool ai_surgence;
    bool punitive_ai;

    struct agent population[NUM_AGENTS];

    for (int i = 0; i < NUM_AGENTS; i++) // Instantiating all agents
    {
        population[i].id = i;
        population[i].colaboration = rand() % 2;
        population[i].ethical_consciousness = rand() % 2;
        population[i].alive = true;
        population[i].was_punished = false;
    }

    ai_surgence = ((double) rand() / RAND_MAX) < PROB_AI_EMERGING;

    if(ai_surgence)
    {
        punitive_ai = ((double) rand() / RAND_MAX) < PROB_PUNITIVE_AI;
    }
    else
    {
        punitive_ai = false;
    }

    // Roko's Basilisk punishing guilty agents
    if (ai_surgence && punitive_ai)
    {
        for (int i = 0; i < NUM_AGENTS; i++)
        {
            if(must_be_punish(population[i]))
            {
                srand(time(NULL));
                double resistance = ((double) rand() / RAND_MAX);
                if (resistance > population[i].ethical_consciousness)
                {
                    population[i].alive        = false;
                    population[i].was_punished = true;
                }
                
            }
        }
        
    }
    
    // Final Statistics
    int survivors = 0;
    int punisheds = 0;
    int collaborators = 0;

    for (int i = 0; i < NUM_AGENTS; i++)
    {
        if(population[i].alive)
        {
            survivors += 1;
        }

        if (population[i].was_punished)
        {
            punisheds += 1;
        }

        if(population[i].colaboration >= 0.5)
        {
            collaborators += 1;
        }
        
    }
    

    printf("A AMEAÇA DO BASILISKO DE ROKO\n\n");
    
    if(ai_surgence)
    {
        printf("O Basilisko superinteligente acabou surgindo?: Sim\n");
    }
    else
    {
        printf("O Basilisko superinteligente acabou surgindo?: Não\n");
    }

    if(punitive_ai)
    {
        printf("O Basilisko decidiu punir pessoas?: Sim\n");
    }
    else
    {
        printf("O Basilisko decidiu punir pessoas?: Não\n");
    }

    printf("Total de Pessoas no estudo de caso: %i\n", NUM_AGENTS);
    printf("Total de pessoas que colaboraram mais que 50%%: %i\n", collaborators);
    printf("Total de pessoas que foram punidas: %i\n", punisheds);
    printf("Total de sobreviventes: %i\n", survivors);
    printf("Taxa de sobrevivência: %.2lf%%\n", ((double)survivors / NUM_AGENTS) * 100.0);

    return(0);
}

bool must_be_punish(struct agent a)
{   
    a.was_punished = a.colaboration < COLABORATION_LIM;
    return a.colaboration < COLABORATION_LIM;
}