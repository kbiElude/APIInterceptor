/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Tests for BlockSequence: elements keep their place as it grows, a block holds many of them, and it can be searched from both ends, swapped and moved.
 */
#include "capture/api_dumper_dll/block_sequence.h"
#include <gtest/gtest.h>
#include <stdint.h>

namespace
{
    /* Big enough that a block holds only a few of them. */
    struct BigElement
    {
        uint8_t  padding_u8vec[100000] = {};
        uint32_t value                 = 0;
    };

    typedef Capture::APIDumperDLL::BlockSequence<BigElement> BigSequence;

    BigElement make_element(const uint32_t& in_value)
    {
        BigElement result;

        result.value = in_value;

        return result;
    }
}

TEST(BlockSequence, ABlockHoldsManyElementsAndAnElementBiggerThanABlockGetsOne)
{
    struct HugeElement
    {
        uint8_t padding_u8vec[1024 * 1024];
    };

    EXPECT_EQ(Capture::APIDumperDLL::BlockSequence<uint8_t>::get_n_elements_per_block(),
              256u * 1024u);
    EXPECT_EQ(BigSequence::get_n_elements_per_block(),
              2u);
    EXPECT_EQ(Capture::APIDumperDLL::BlockSequence<HugeElement>::get_n_elements_per_block(),
              1u);
}

TEST(BlockSequence, AnEmptySequenceHoldsNothing)
{
    BigSequence sequence;

    EXPECT_TRUE(sequence.is_empty() );
    EXPECT_EQ(sequence.get_n_elements(),
              0u);
    EXPECT_EQ(sequence.get_n_blocks(),
              0u);
}

TEST(BlockSequence, ElementsAreKeptInOrderAcrossBlocksAndTakeOneAllocationPerBlock)
{
    BigSequence sequence;

    for (uint32_t n_element = 0;
                  n_element < 5;
                ++n_element)
    {
        sequence.push_back(make_element(n_element * 10) );
    }

    EXPECT_FALSE(sequence.is_empty() );
    EXPECT_EQ(sequence.get_n_elements(),
              5u);
    EXPECT_EQ(sequence.get_n_blocks(),
              3u);

    for (uint32_t n_element = 0;
                  n_element < 5;
                ++n_element)
    {
        EXPECT_EQ(sequence.get(n_element).value,
                  n_element * 10);
    }
}

TEST(BlockSequence, ElementsStayWhereTheyAreWhenTheSequenceGrows)
{
    BigSequence sequence;

    sequence.push_back(make_element(1) );

    const BigElement* const first_element_ptr = &sequence.get(0);

    for (uint32_t n_element = 0;
                  n_element < 40;
                ++n_element)
    {
        sequence.push_back(make_element(n_element) );
    }

    EXPECT_EQ(&sequence.get(0),
              first_element_ptr);
    EXPECT_EQ(sequence.get(0).value,
              1u);
}

TEST(BlockSequence, TheLastMatchIsFoundFromTheEndAndCanBeChanged)
{
    BigSequence sequence;

    for (uint32_t n_element = 0;
                  n_element < 7;
                ++n_element)
    {
        sequence.push_back(make_element(n_element % 3) );
    }

    /* Values: 0 1 2 0 1 2 0, in blocks of two. */
    const auto is_one_func = [](const BigElement& in_element)
    {
        return (in_element.value == 1);
    };
    const auto is_nine_func = [](const BigElement& in_element)
    {
        return (in_element.value == 9);
    };

    BigElement* const found_ptr = sequence.find_last_ptr(is_one_func);

    ASSERT_NE(found_ptr,
              nullptr);
    EXPECT_EQ(found_ptr,
              &sequence.get(4) );

    found_ptr->value = 9;

    EXPECT_EQ(sequence.get(4).value,
              9u);
    EXPECT_EQ(sequence.find_last_ptr(is_one_func),
              &sequence.get(1) );
    EXPECT_EQ(sequence.find_last_ptr(is_nine_func),
              &sequence.get(4) );
}

TEST(BlockSequence, TheFirstMatchIsFoundFromTheStartAndNothingGivesNull)
{
    BigSequence sequence;

    for (uint32_t n_element = 0;
                  n_element < 7;
                ++n_element)
    {
        sequence.push_back(make_element(n_element % 3) );
    }

    const auto is_two_func = [](const BigElement& in_element)
    {
        return (in_element.value == 2);
    };
    const auto is_nine_func = [](const BigElement& in_element)
    {
        return (in_element.value == 9);
    };
    const BigSequence& const_sequence = sequence;

    EXPECT_EQ(const_sequence.find_first_ptr(is_two_func),
              &const_sequence.get(2) );
    EXPECT_EQ(const_sequence.find_first_ptr(is_nine_func),
              nullptr);
    EXPECT_EQ(sequence.find_last_ptr(is_nine_func),
              nullptr);
}

TEST(BlockSequence, SearchingAnEmptySequenceFindsNothing)
{
    BigSequence       sequence;
    const BigSequence& const_sequence = sequence;
    const auto        any_func        = [](const BigElement&)
    {
        return true;
    };

    EXPECT_EQ(sequence.find_last_ptr(any_func),
              nullptr);
    EXPECT_EQ(const_sequence.find_first_ptr(any_func),
              nullptr);
}

TEST(BlockSequence, SwapExchangesTheElements)
{
    BigSequence first_sequence;
    BigSequence second_sequence;

    first_sequence.push_back(make_element(1) );
    first_sequence.push_back(make_element(2) );
    first_sequence.push_back(make_element(3) );
    second_sequence.push_back(make_element(7) );

    first_sequence.swap(second_sequence);

    EXPECT_EQ(first_sequence.get_n_elements(),
              1u);
    EXPECT_EQ(first_sequence.get(0).value,
              7u);
    EXPECT_EQ(second_sequence.get_n_elements(),
              3u);
    EXPECT_EQ(second_sequence.get(2).value,
              3u);
    EXPECT_EQ(second_sequence.get_n_blocks(),
              2u);
}

TEST(BlockSequence, MovingTakesTheElementsAndLeavesTheSourceEmpty)
{
    BigSequence source;

    source.push_back(make_element(4) );
    source.push_back(make_element(5) );
    source.push_back(make_element(6) );

    BigSequence target(std::move(source) );

    EXPECT_EQ(target.get_n_elements(),
              3u);
    EXPECT_EQ(target.get(2).value,
              6u);
    EXPECT_TRUE(source.is_empty() );
    EXPECT_EQ(source.get_n_blocks(),
              0u);

    /* The source can be filled again. */
    source.push_back(make_element(8) );

    EXPECT_EQ(source.get(0).value,
              8u);
}
