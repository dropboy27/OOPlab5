#include "tree.h"
#include <gtest/gtest.h>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>

// проверяем счетчик живых наблюдений
TEST(ObservationTest, Lifetime)
{
    EXPECT_EQ(Observation::counting_count(), 0);

    {
        Observation first("Moscow", -5, 60);
        EXPECT_EQ(Observation::counting_count(), 1);

        Observation copy(first);
        EXPECT_EQ(Observation::counting_count(), 2);
        EXPECT_EQ(copy.get_city(), "Moscow");

        Observation moved(std::move(first));
        EXPECT_EQ(Observation::counting_count(), 3);
        EXPECT_EQ(moved.get_city(), "Moscow");

        first = copy;
        copy = std::move(moved);
        EXPECT_EQ(Observation::counting_count(), 3);
    }

    EXPECT_EQ(Observation::counting_count(), 0);
}

// проверяем сравнение и недопустимые данные
TEST(ObservationTest, ComparisonAndValidation)
{
    Observation first("Moscow", -5, 60);
    Observation same("Kazan", -5, 80);
    Observation warmer("Sochi", 7, 70);

    EXPECT_TRUE(first == same);
    EXPECT_FALSE(first < same);
    EXPECT_FALSE(same < first);
    EXPECT_FALSE(first < first);
    EXPECT_TRUE(first < warmer);
    EXPECT_FALSE(warmer < first);

    EXPECT_THROW(Observation("", 0, -1), std::invalid_argument);
    EXPECT_THROW(Observation("", 0, 101), std::invalid_argument);
    EXPECT_THROW(Observation("", std::numeric_limits<double>::quiet_NaN(), 50), std::invalid_argument);
    EXPECT_THROW(Observation("", std::numeric_limits<double>::infinity(), 50), std::invalid_argument);
    EXPECT_THROW(Observation("", 0, std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
}

// проверяем добавление и запрет дубликатов
TEST(TreeTest, InsertAndDuplicate)
{
    Tree tree;

    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0u);
    EXPECT_TRUE(tree.insert(Observation("Moscow", 0, 60)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.height(), 1u);
    EXPECT_FALSE(tree.insert(Observation("Kazan", 0, 80)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_TRUE(tree.insert(Observation("Tver", 0.00000001, 70)));
    EXPECT_EQ(tree.size(), 2u);
}

// проверяем поиск и истечение ссылки после удаления
TEST(TreeTest, Search)
{
    Tree tree;

    EXPECT_TRUE(tree.find(Observation("", -5, 0)).expired());
    tree.insert(Observation("Moscow", -5, 60));
    std::weak_ptr<const Observation> found = tree.find(Observation("ignored", -5, 0));

    {
        std::shared_ptr<const Observation> record = found.lock();
        ASSERT_NE(record, nullptr);
        EXPECT_EQ(record->get_city(), "Moscow");
        EXPECT_DOUBLE_EQ(record->get_humidity(), 60.0);
    }

    EXPECT_TRUE(tree.find(Observation("", 10, 0)).expired());
    EXPECT_TRUE(tree.remove(Observation("", -5, 0)));
    EXPECT_TRUE(found.expired());
    EXPECT_TRUE(tree.find(Observation("", -5, 0)).expired());
}

// проверяем обходы и высоту дерева
TEST(TreeTest, TraversalAndHeight)
{
    Tree tree;
    tree.insert(Observation("Moscow", 0, 70));
    tree.insert(Observation("Kazan", -5, 65));
    tree.insert(Observation("Sochi", 7, 80));
    tree.insert(Observation("Omsk", -10, 55));
    tree.insert(Observation("Tver", -2, 75));
    tree.insert(Observation("Pskov", 3, 60));

    std::ostringstream forward;
    std::ostringstream backward;
    tree.print(forward);
    tree.print_reverse(backward);

    EXPECT_EQ(tree.height(), 3u);
    EXPECT_EQ(forward.str(), "Omsk -10 55\nKazan -5 65\nTver -2 75\nMoscow 0 70\nPskov 3 60\nSochi 7 80\n");
    EXPECT_EQ(backward.str(), "Sochi 7 80\nPskov 3 60\nMoscow 0 70\nTver -2 75\nKazan -5 65\nOmsk -10 55\n");
}

// проверяем удаление листа и отсутствующей записи
TEST(TreeTest, RemoveLeaf)
{
    Tree tree;
    tree.insert(Observation("A", 0, 10));
    tree.insert(Observation("B", -5, 20));
    tree.insert(Observation("C", 7, 30));

    EXPECT_TRUE(tree.remove(Observation("", -5, 0)));
    EXPECT_EQ(tree.size(), 2u);
    EXPECT_EQ(Observation::counting_count(), 2);
    EXPECT_FALSE(tree.remove(Observation("", -5, 0)));
    EXPECT_FALSE(tree.remove(Observation("", 99, 0)));
    EXPECT_EQ(tree.size(), 2u);

    std::ostringstream output;
    tree.print(output);
    EXPECT_EQ(output.str(), "A 0 10\nC 7 30\n");
}

// проверяем удаление узла с одним ребенком
TEST(TreeTest, RemoveOneChild)
{
    Tree tree;
    tree.insert(Observation("A", 0, 10));
    tree.insert(Observation("B", -5, 20));
    tree.insert(Observation("C", -10, 30));

    EXPECT_TRUE(tree.remove(Observation("", -5, 0)));
    EXPECT_EQ(tree.size(), 2u);
    EXPECT_EQ(tree.height(), 2u);

    std::ostringstream output;
    tree.print(output);
    EXPECT_EQ(output.str(), "C -10 30\nA 0 10\n");

    EXPECT_TRUE(tree.remove(Observation("", 0, 0)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.height(), 1u);
    EXPECT_TRUE(tree.remove(Observation("", -10, 0)));
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0u);
}

// проверяем удаление узла с двумя детьми
TEST(TreeTest, RemoveTwoChildren)
{
    Tree tree;
    tree.insert(Observation("A", 0, 10));
    tree.insert(Observation("B", -5, 20));
    tree.insert(Observation("C", 7, 30));
    tree.insert(Observation("D", 3, 40));
    tree.insert(Observation("E", 4, 50));
    tree.insert(Observation("F", 10, 60));

    std::weak_ptr<const Observation> removed = tree.find(Observation("", 0, 0));
    std::weak_ptr<const Observation> successor = tree.find(Observation("", 3, 0));

    EXPECT_TRUE(tree.remove(Observation("", 0, 0)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_EQ(Observation::counting_count(), 5);
    EXPECT_TRUE(removed.expired());
    EXPECT_FALSE(successor.expired());
    EXPECT_EQ(successor.lock(), tree.find(Observation("", 3, 0)).lock());

    std::ostringstream output;
    tree.print(output);
    EXPECT_EQ(output.str(), "B -5 20\nD 3 40\nE 4 50\nC 7 30\nF 10 60\n");
}

// проверяем выборку по критериям
TEST(TreeTest, Criteria)
{
    Tree tree;
    tree.insert(Observation("A", -2, 10));
    tree.insert(Observation("B", 0, 20));
    tree.insert(Observation("C", 3, 30));
    tree.insert(Observation("D", -5, 40));
    tree.insert(Observation("E", 1, 50));

    std::size_t size = tree.size();
    std::size_t height = tree.height();
    std::ostringstream before;
    tree.print(before);

    NegativeCriterion negative;
    AllCriterion all;
    Selection selected = tree.select(negative);
    Selection everything = tree.select(all);

    ASSERT_EQ(selected.size(), 2u);
    EXPECT_DOUBLE_EQ(selected.get(0).lock()->get_temperature(), -5.0);
    EXPECT_DOUBLE_EQ(selected.get(1).lock()->get_temperature(), -2.0);
    EXPECT_EQ(everything.size(), 5u);
    EXPECT_EQ(tree.size(), size);
    EXPECT_EQ(tree.height(), height);

    std::ostringstream after;
    tree.print(after);
    EXPECT_EQ(before.str(), after.str());
}

// проверяем пустую выборку
TEST(SelectionTest, Empty)
{
    Tree tree;
    NegativeCriterion negative;
    Selection selection = tree.select(negative);

    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.size(), 0u);
    EXPECT_EQ(selection.capacity(), 0u);
    EXPECT_TRUE(selection.get(0).expired());

    Selection copy(selection);
    Selection moved(std::move(copy));
    EXPECT_TRUE(copy.empty());
    EXPECT_TRUE(moved.empty());

    tree.insert(Observation("A", 0, 10));
    tree.insert(Observation("B", 3, 20));
    selection = tree.select(negative);
    EXPECT_TRUE(selection.empty());

    std::ostringstream output;
    output << selection;
    EXPECT_EQ(output.str(), "0\n");
}

// проверяем расширение и копирование выборки
TEST(SelectionTest, GrowthAndCopy)
{
    Tree tree;

    for (int i = 0; i < 9; i++)
    {
        tree.insert(Observation("City", i, 50));
    }

    AllCriterion all;
    Selection original = tree.select(all);
    EXPECT_EQ(original.size(), 9u);
    EXPECT_EQ(original.capacity(), 16u);

    Selection copy(original);
    Selection assigned;
    assigned.add(original.get(0));
    assigned = original;
    original = Selection();

    EXPECT_TRUE(original.empty());
    ASSERT_EQ(copy.size(), 9u);
    ASSERT_EQ(assigned.size(), 9u);

    for (int i = 0; i < 9; i++)
    {
        EXPECT_DOUBLE_EQ(copy.get(i).lock()->get_temperature(), i);
        EXPECT_EQ(copy.get(i).lock(), assigned.get(i).lock());
    }

    EXPECT_TRUE(tree.remove(Observation("", 4, 0)));
    EXPECT_EQ(copy.size(), 9u);
    EXPECT_EQ(assigned.size(), 9u);
    EXPECT_TRUE(copy.get(4).expired());
    EXPECT_TRUE(assigned.get(4).expired());
    EXPECT_FALSE(copy.get(5).expired());
}

// проверяем перемещение выборки
TEST(SelectionTest, Move)
{
    Tree tree;
    tree.insert(Observation("A", -2, 10));
    tree.insert(Observation("B", 1, 20));
    AllCriterion all;
    Selection original = tree.select(all);

    Selection moved(std::move(original));
    EXPECT_TRUE(original.empty());
    EXPECT_EQ(original.capacity(), 0u);
    ASSERT_EQ(moved.size(), 2u);
    EXPECT_DOUBLE_EQ(moved.get(0).lock()->get_temperature(), -2.0);

    Selection assigned;
    assigned.add(tree.find(Observation("", 1, 0)));
    assigned = std::move(moved);

    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.capacity(), 0u);
    ASSERT_EQ(assigned.size(), 2u);
    EXPECT_DOUBLE_EQ(assigned.get(1).lock()->get_temperature(), 1.0);
}

// проверяем перемещение дерева
TEST(TreeTest, Move)
{
    EXPECT_EQ(Observation::counting_count(), 0);
    std::weak_ptr<const Observation> saved;

    {
        Tree original;
        original.insert(Observation("A", 0, 10));
        original.insert(Observation("B", -2, 20));
        saved = original.find(Observation("", 0, 0));

        Tree moved(std::move(original));
        EXPECT_EQ(original.size(), 0u);
        EXPECT_EQ(original.height(), 0u);
        EXPECT_EQ(moved.size(), 2u);
        EXPECT_FALSE(saved.expired());

        Tree assigned;
        assigned.insert(Observation("Old", 99, 30));
        std::weak_ptr<const Observation> old = assigned.find(Observation("", 99, 0));
        assigned = std::move(moved);

        EXPECT_EQ(moved.size(), 0u);
        EXPECT_EQ(moved.height(), 0u);
        EXPECT_EQ(assigned.size(), 2u);
        EXPECT_TRUE(old.expired());
        EXPECT_EQ(saved.lock(), assigned.find(Observation("", 0, 0)).lock());
    }

    EXPECT_TRUE(saved.expired());
    EXPECT_EQ(Observation::counting_count(), 0);
}

// проверяем истечение ссылок и уничтожение наблюдений
TEST(SelectionTest, ExpirationAndLifetime)
{
    EXPECT_EQ(Observation::counting_count(), 0);
    Selection selection;
    std::weak_ptr<const Observation> found;

    {
        Tree tree;
        tree.insert(Observation("A", -5, 10));
        tree.insert(Observation("B", -2, 20));
        tree.insert(Observation("C", 0, 30));
        NegativeCriterion negative;
        selection = tree.select(negative);
        found = tree.find(Observation("", -5, 0));

        EXPECT_EQ(Observation::counting_count(), 3);
        EXPECT_TRUE(tree.remove(Observation("", -5, 0)));
        EXPECT_EQ(Observation::counting_count(), 2);
        EXPECT_EQ(selection.size(), 2u);
        EXPECT_TRUE(found.expired());
        EXPECT_TRUE(selection.get(0).expired());
        EXPECT_FALSE(selection.get(1).expired());
    }

    EXPECT_EQ(Observation::counting_count(), 0);
    EXPECT_EQ(selection.size(), 2u);
    EXPECT_TRUE(selection.get(1).expired());
}

// проверяем вывод истекшей ссылки
TEST(SelectionTest, PrintingExpired)
{
    Tree tree;
    tree.insert(Observation("Moscow", -5, 60));
    NegativeCriterion negative;
    Selection selection = tree.select(negative);

    std::ostringstream before;
    before << selection;
    EXPECT_EQ(before.str(), "1\nMoscow -5 60\n");

    tree.remove(Observation("", -5, 0));

    std::ostringstream after;
    after << selection;
    EXPECT_EQ(after.str(), "1\nexpired\n");
}
