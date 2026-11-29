#include "temperature_set.h"

#include <gtest/gtest.h>
#include <sstream>
#include <utility>

TEST(TemperatureTest, DefaultIsZeroCelsius) {
    EXPECT_TRUE(Temperature() == Temperature(0.0, 'C'));
}

TEST(TemperatureTest, ConvertsAllUnits) {
    EXPECT_TRUE(Temperature(0.0, 'C') == Temperature(32.0, 'F'));
    EXPECT_TRUE(Temperature(0.0, 'C') == Temperature(273.15, 'K'));
    EXPECT_TRUE(Temperature(100.0, 'C') == Temperature(212.0, 'F'));
    EXPECT_TRUE(Temperature(-40.0, 'C') == Temperature(-40.0, 'F'));
    EXPECT_TRUE(Temperature(36.6, 'C') == Temperature(97.88, 'F'));
    EXPECT_TRUE(Temperature(36.6, 'C') == Temperature(309.75, 'K'));
}

TEST(TemperatureTest, UsesSixDecimalPlaces) {
    EXPECT_TRUE(Temperature(0.0000004, 'C') == Temperature(0.0, 'C'));
    EXPECT_FALSE(Temperature(0.0000006, 'C') == Temperature(0.0, 'C'));
    EXPECT_FALSE(Temperature(20.000001, 'C') == Temperature(20.0, 'C'));
}

TEST(TemperatureTest, OutputUsesCelsius) {
    std::ostringstream out;
    out << Temperature(212.0, 'F') << ", " << Temperature(-0.0000001, 'C')
        << ", " << Temperature(20.000001, 'C');
    EXPECT_EQ(out.str(), "100 C, 0 C, 20.000001 C");
}

TEST(TemperatureSetTest, EmptySet) {
    TemperatureSet set;
    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.size(), 0u);
    EXPECT_FALSE(set.contains(Temperature(0.0, 'C')));
    EXPECT_FALSE(set(Temperature(32.0, 'F')));
    EXPECT_FALSE(set.remove(Temperature(0.0, 'C')));
}

TEST(TemperatureSetTest, AddRejectsCanonicalDuplicates) {
    TemperatureSet set;
    EXPECT_TRUE(set.add(Temperature(0.0, 'C')));
    EXPECT_FALSE(set.add(Temperature(32.0, 'F')));
    EXPECT_FALSE(set.add(Temperature(273.15, 'K')));
    EXPECT_TRUE(set.add(Temperature(100.0, 'C')));
    EXPECT_EQ(set.size(), 2u);
    EXPECT_FALSE(set.empty());
}

TEST(TemperatureSetTest, MembershipOperatorsAgree) {
    TemperatureSet set;
    set += Temperature(20.0, 'C');
    EXPECT_TRUE(set.contains(Temperature(68.0, 'F')));
    EXPECT_TRUE(set(Temperature(293.15, 'K')));
    EXPECT_FALSE(set.contains(Temperature(21.0, 'C')));
    EXPECT_FALSE(set(Temperature(21.0, 'C')));
}

TEST(TemperatureSetTest, RemoveShiftsAndPreservesOrder) {
    TemperatureSet set;
    set += Temperature(30.0, 'C');
    set += Temperature(10.0, 'C');
    set += Temperature(20.0, 'C');
    set += Temperature(40.0, 'C');
    EXPECT_TRUE(set.remove(Temperature(50.0, 'F')));
    EXPECT_FALSE(set.remove(Temperature(10.0, 'C')));
    EXPECT_EQ(set.size(), 3u);
    std::ostringstream out;
    out << set;
    EXPECT_EQ(out.str(), "{ 30 C, 20 C, 40 C }");
}

TEST(TemperatureSetTest, RemoveFirstLastAndOnlyElement) {
    TemperatureSet set;
    set += Temperature(1.0, 'C');
    set += Temperature(2.0, 'C');
    set += Temperature(3.0, 'C');
    EXPECT_TRUE(set.remove(Temperature(1.0, 'C')));
    EXPECT_TRUE(set.remove(Temperature(3.0, 'C')));
    EXPECT_TRUE(set.remove(Temperature(2.0, 'C')));
    EXPECT_TRUE(set.empty());
    EXPECT_FALSE(set.remove(Temperature(2.0, 'C')));
    EXPECT_TRUE(set.add(Temperature(4.0, 'C')));
}

TEST(TemperatureSetTest, CopyConstructorIsIndependent) {
    TemperatureSet original;
    original += Temperature(10.0, 'C');
    original += Temperature(20.0, 'C');
    TemperatureSet copy(original);
    EXPECT_TRUE(copy == original);
    copy -= Temperature(10.0, 'C');
    copy += Temperature(30.0, 'C');
    EXPECT_TRUE(original.contains(Temperature(10.0, 'C')));
    EXPECT_FALSE(original.contains(Temperature(30.0, 'C')));
    original += Temperature(40.0, 'C');
    EXPECT_FALSE(copy.contains(Temperature(40.0, 'C')));
}

TEST(TemperatureSetTest, CopyAssignmentReplacesExistingData) {
    TemperatureSet source;
    source += Temperature(10.0, 'C');
    TemperatureSet target;
    target += Temperature(99.0, 'C');
    EXPECT_EQ(&(target = source), &target);
    EXPECT_TRUE(target == source);
    target += Temperature(20.0, 'C');
    EXPECT_EQ(source.size(), 1u);
    EXPECT_FALSE(target.contains(Temperature(99.0, 'C')));
}

TEST(TemperatureSetTest, CopySelfAssignment) {
    TemperatureSet set;
    set += Temperature(10.0, 'C');
    set = set;
    EXPECT_EQ(set.size(), 1u);
    EXPECT_TRUE(set(Temperature(10.0, 'C')));
}

TEST(TemperatureSetTest, CopyAndAssignEmptySet) {
    TemperatureSet empty;
    TemperatureSet copy(empty);
    EXPECT_TRUE(copy.empty());
    TemperatureSet target;
    target += Temperature(10.0, 'C');
    target = empty;
    EXPECT_TRUE(target.empty());
    EXPECT_TRUE(target.add(Temperature(20.0, 'C')));
}

TEST(TemperatureSetTest, MoveConstructorEmptiesSource) {
    TemperatureSet source;
    source += Temperature(10.0, 'C');
    TemperatureSet target(std::move(source));
    EXPECT_TRUE(target(Temperature(10.0, 'C')));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.size(), 0u);
    EXPECT_FALSE(source(Temperature(10.0, 'C')));
    EXPECT_TRUE(source.add(Temperature(20.0, 'C')));
    EXPECT_FALSE(target(Temperature(20.0, 'C')));
}

TEST(TemperatureSetTest, MoveAssignmentReplacesDataAndEmptiesSource) {
    TemperatureSet source;
    source += Temperature(10.0, 'C');
    TemperatureSet target;
    target += Temperature(99.0, 'C');
    EXPECT_EQ(&(target = std::move(source)), &target);
    EXPECT_EQ(target.size(), 1u);
    EXPECT_TRUE(target(Temperature(10.0, 'C')));
    EXPECT_FALSE(target(Temperature(99.0, 'C')));
    EXPECT_TRUE(source.empty());
    EXPECT_TRUE(source.add(Temperature(20.0, 'C')));
}

TEST(TemperatureSetTest, MoveSelfAssignment) {
    TemperatureSet set;
    set += Temperature(10.0, 'C');
    TemperatureSet& same = set;
    set = std::move(same);
    EXPECT_EQ(set.size(), 1u);
    EXPECT_TRUE(set(Temperature(10.0, 'C')));
}

TEST(TemperatureSetTest, MoveFromEmptySet) {
    TemperatureSet empty;
    TemperatureSet moved(std::move(empty));
    EXPECT_TRUE(empty.empty());
    EXPECT_TRUE(moved.empty());
    TemperatureSet target;
    target += Temperature(1.0, 'C');
    target = std::move(moved);
    EXPECT_TRUE(target.empty());
    EXPECT_TRUE(moved.empty());
    EXPECT_TRUE(target.add(Temperature(2.0, 'C')));
}

TEST(TemperatureSetTest, ElementOperatorsReturnReferenceForChains) {
    TemperatureSet set;
    EXPECT_EQ(&(set += Temperature(10.0, 'C')), &set);
    (set += Temperature(20.0, 'C')) += Temperature(30.0, 'C');
    EXPECT_EQ(set.size(), 3u);
    EXPECT_EQ(&(set -= Temperature(20.0, 'C')), &set);
    (set -= Temperature(10.0, 'C')) -= Temperature(30.0, 'C');
    EXPECT_TRUE(set.empty());
}

TEST(TemperatureSetTest, SetOperationsDoNotChangeOperands) {
    TemperatureSet a;
    a += Temperature(0.0, 'C');
    a += Temperature(100.0, 'C');
    TemperatureSet b;
    b += Temperature(212.0, 'F');
    b += Temperature(20.0, 'C');
    TemperatureSet before_a(a);
    TemperatureSet before_b(b);

    TemperatureSet united = a | b;
    EXPECT_EQ(united.size(), 3u);
    EXPECT_TRUE(united(Temperature(0.0, 'C')));
    EXPECT_TRUE(united(Temperature(100.0, 'C')));
    EXPECT_TRUE(united(Temperature(20.0, 'C')));

    TemperatureSet common = a & b;
    EXPECT_EQ(common.size(), 1u);
    EXPECT_TRUE(common(Temperature(100.0, 'C')));

    TemperatureSet difference = a - b;
    EXPECT_EQ(difference.size(), 1u);
    EXPECT_TRUE(difference(Temperature(0.0, 'C')));
    EXPECT_TRUE(a == before_a);
    EXPECT_TRUE(b == before_b);
}

TEST(TemperatureSetTest, SetOperationsWithEmptyAndSelf) {
    TemperatureSet empty;
    TemperatureSet set;
    set += Temperature(10.0, 'C');
    EXPECT_TRUE((set | empty) == set);
    EXPECT_TRUE((empty | set) == set);
    EXPECT_TRUE((set & empty).empty());
    EXPECT_TRUE((empty & set).empty());
    EXPECT_TRUE((set - empty) == set);
    EXPECT_TRUE((empty - set).empty());
    EXPECT_TRUE((set | set) == set);
    EXPECT_TRUE((set & set) == set);
    EXPECT_TRUE((set - set).empty());
    EXPECT_TRUE((empty | empty).empty());
}

TEST(TemperatureSetTest, EqualityIgnoresInsertionOrder) {
    TemperatureSet a;
    a += Temperature(0.0, 'C');
    a += Temperature(100.0, 'C');
    TemperatureSet b;
    b += Temperature(212.0, 'F');
    b += Temperature(32.0, 'F');
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    b -= Temperature(0.0, 'C');
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    b += Temperature(20.0, 'C');
    EXPECT_FALSE(a == b);
}

TEST(TemperatureSetTest, OutputFormatAndInsertionOrder) {
    TemperatureSet set;
    std::ostringstream empty_out;
    empty_out << set;
    EXPECT_EQ(empty_out.str(), "{ }");
    set += Temperature(100.0, 'C');
    set += Temperature(32.0, 'F');
    set += Temperature(-40.0, 'C');
    std::ostringstream out;
    out << set;
    EXPECT_EQ(out.str(), "{ 100 C, 0 C, -40 C }");
}

TEST(TemperatureSetTest, StressThousandElements) {
    TemperatureSet set;
    for (int i = 0; i < 1000; ++i) {
        ASSERT_TRUE(set.add(Temperature(i, 'C')));
    }
    EXPECT_EQ(set.size(), 1000u);
    for (int i = 0; i < 1000; ++i) {
        EXPECT_FALSE(set.add(Temperature(i * 9.0 / 5.0 + 32.0, 'F')));
        EXPECT_TRUE(set(Temperature(i + 273.15, 'K')));
    }
    EXPECT_EQ(set.size(), 1000u);
}
