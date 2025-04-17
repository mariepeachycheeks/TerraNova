#include <iostream>
#include <cmath>

using namespace std;
typedef pair<int, int> Pair;
struct Node
{
    int x, y;
    int distanceFromStart, distanceFromGoal, heuristic; // heuristique = dS+dG
    Node *parent;
    Node(int x, int y, int g, int h, Node *parent = nullptr)
        : x(x), y(y), distanceFromStart(g), distanceFromGoal(h), heuristic(g + h), parent(parent) {}

    struct CompareNodes
    {
        bool operator()(const Node *a, const Node *b)
        {
            return a->heuristic > b->heuristic; // Smallest heuristic has highest priority
        }
    };

    static int calculerHeuristic(int x1, int y1, int x2, int y2)
    {
        return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
    }
};
