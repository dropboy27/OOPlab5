#include "tree.h"
#include <iostream>

int main()
{
    {
        Tree tree;
        tree.insert(Observation("Moscow", 0, 70));
        tree.insert(Observation("Kazan", -5, 65));
        tree.insert(Observation("Sochi", 7, 80));
        tree.insert(Observation("Omsk", -10, 55));
        tree.insert(Observation("Tver", -2, 75));
        tree.insert(Observation("Pskov", 3, 60));

        std::cout << "Inorder:\n";
        tree.print(std::cout);

        AllCriterion all;
        std::cout << "All observations:\n" << tree.select(all);

        NegativeCriterion negative;
        Selection selection = tree.select(negative);
        std::cout << "Negative temperatures:\n" << selection;

        tree.remove(Observation("", -5, 0));
        std::cout << "After removing -5:\n" << selection;
    }

    std::cout << "Alive: " << Observation::counting_count() << '\n';
    return 0;
}
