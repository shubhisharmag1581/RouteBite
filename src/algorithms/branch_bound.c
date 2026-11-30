#include <stdio.h>

#define BB_ITEMS 4
#define BB_MAX_NODES 100


typedef struct
{
    int level;
    int weight;
    int value;
    int bound;
} BBNode;


int bbWeights[BB_ITEMS] =
{
    2,
    3,
    4,
    5
};


int bbValues[BB_ITEMS] =
{
    12,
    20,
    25,
    30
};


int bbCapacity = 7;


int calculateBound(
    BBNode node)
{
    if (node.weight >=
        bbCapacity)
    {
        return 0;
    }


    int result =
        node.value;


    int totalWeight =
        node.weight;


    int index =
        node.level + 1;


    while (
        index < BB_ITEMS &&
        totalWeight +
        bbWeights[index] <=
        bbCapacity
    )
    {
        totalWeight +=
            bbWeights[index];


        result +=
            bbValues[index];


        index++;
    }


    if (index < BB_ITEMS)
    {
        int remaining =
            bbCapacity -
            totalWeight;


        result +=
            (
                remaining *
                bbValues[index]
            )
            /
            bbWeights[index];
    }


    return result;
}


void runFIFOBranchBound(void)
{
    BBNode queue[BB_MAX_NODES];

    int front = 0;

    int rear = 0;

    int best = 0;


    BBNode root =
    {
        -1,
        0,
        0,
        0
    };


    root.bound =
        calculateBound(root);


    queue[rear++] =
        root;


    while (front < rear)
    {
        BBNode current =
            queue[front++];


        if (current.bound <=
            best)
        {
            continue;
        }


        int next =
            current.level + 1;


        if (next >= BB_ITEMS)
            continue;


        BBNode include =
        {
            next,

            current.weight +
            bbWeights[next],

            current.value +
            bbValues[next],

            0
        };


        if (include.weight <=
            bbCapacity &&
            include.value > best)
        {
            best =
                include.value;
        }


        include.bound =
            calculateBound(include);


        if (include.bound >
            best &&
            rear < BB_MAX_NODES)
        {
            queue[rear++] =
                include;
        }


        BBNode exclude =
        {
            next,
            current.weight,
            current.value,
            0
        };


        exclude.bound =
            calculateBound(exclude);


        if (exclude.bound >
            best &&
            rear < BB_MAX_NODES)
        {
            queue[rear++] =
                exclude;
        }
    }


    printf(
        "FIFO Branch & Bound Best: %d\n",
        best
    );
}


void runLIFOBranchBound(void)
{
    BBNode stack[BB_MAX_NODES];

    int top = 0;

    int best = 0;


    BBNode root =
    {
        -1,
        0,
        0,
        0
    };


    root.bound =
        calculateBound(root);


    stack[top++] =
        root;


    while (top > 0)
    {
        BBNode current =
            stack[--top];


        if (current.bound <=
            best)
        {
            continue;
        }


        int next =
            current.level + 1;


        if (next >= BB_ITEMS)
            continue;


        BBNode exclude =
        {
            next,
            current.weight,
            current.value,
            0
        };


        exclude.bound =
            calculateBound(exclude);


        if (exclude.bound >
            best &&
            top < BB_MAX_NODES)
        {
            stack[top++] =
                exclude;
        }


        BBNode include =
        {
            next,

            current.weight +
            bbWeights[next],

            current.value +
            bbValues[next],

            0
        };


        if (include.weight <=
            bbCapacity &&
            include.value > best)
        {
            best =
                include.value;
        }


        include.bound =
            calculateBound(include);


        if (include.bound >
            best &&
            top < BB_MAX_NODES)
        {
            stack[top++] =
                include;
        }
    }


    printf(
        "LIFO Branch & Bound Best: %d\n",
        best
    );
}


void runLeastCostBranchBound(void)
{
    BBNode nodes[BB_MAX_NODES];

    int count = 0;

    int best = 0;


    BBNode root =
    {
        -1,
        0,
        0,
        0
    };


    root.bound =
        calculateBound(root);


    nodes[count++] =
        root;


    while (count > 0)
    {
        int bestIndex = 0;


        for (int i = 1;
             i < count;
             i++)
        {
            if (nodes[i].bound >
                nodes[bestIndex].bound)
            {
                bestIndex = i;
            }
        }


        BBNode current =
            nodes[bestIndex];


        nodes[bestIndex] =
            nodes[count - 1];


        count--;


        if (current.bound <=
            best)
        {
            continue;
        }


        int next =
            current.level + 1;


        if (next >= BB_ITEMS)
            continue;


        BBNode include =
        {
            next,

            current.weight +
            bbWeights[next],

            current.value +
            bbValues[next],

            0
        };


        if (include.weight <=
            bbCapacity &&
            include.value > best)
        {
            best =
                include.value;
        }


        include.bound =
            calculateBound(include);


        if (include.bound >
            best &&
            count < BB_MAX_NODES)
        {
            nodes[count++] =
                include;
        }


        BBNode exclude =
        {
            next,
            current.weight,
            current.value,
            0
        };


        exclude.bound =
            calculateBound(exclude);


        if (exclude.bound >
            best &&
            count < BB_MAX_NODES)
        {
            nodes[count++] =
                exclude;
        }
    }


    printf(
        "Least-Cost Branch & Bound Best: %d\n",
        best
    );
}


void runBranchBoundDemo(void)
{
    printf("\n========================================\n");
    printf("        BRANCH & BOUND LAB\n");
    printf("========================================\n");


    runFIFOBranchBound();

    runLIFOBranchBound();

    runLeastCostBranchBound();
}