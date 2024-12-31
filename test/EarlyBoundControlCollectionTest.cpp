#include <gtest/gtest.h>
#include <dialogs/Dialog.h>
using namespace core;

TEST(SanityTest, Nothing)
{
	EXPECT_TRUE(true);
}

forms::Control* const nullCtrl = (forms::Control*)42;

TEST(EarlyBoundControlCollection, CopyConstructor_ClonesContents)
{
	forms::EarlyBoundControlCollection const src{nullCtrl, nullCtrl, nullCtrl, nullCtrl};
	forms::EarlyBoundControlCollection obj{src};

	//! @test  Verify objects were copied
	EXPECT_EQ(4, obj.size());

	//! @test  Verify contents were not changed
	EXPECT_EQ(4, ranges::count_if(obj, [](forms::Control const* ctrl){ return ctrl == nullCtrl; }));
}

TEST(EarlyBoundControlCollection, MoveConstructor_TransfersContents)
{
	forms::EarlyBoundControlCollection src{nullCtrl, nullCtrl, nullCtrl, nullCtrl};
	forms::EarlyBoundControlCollection obj{std::move(src)};
	
	//! @test  Verify objects were transferred rather than copied
	EXPECT_EQ(4, obj.size());
	EXPECT_EQ(0, src.size());

	//! @test  Verify contents were not changed
	EXPECT_EQ(4, ranges::count_if(obj, [](forms::Control const* ctrl){ return ctrl == nullCtrl; }));
}

TEST(EarlyBoundControlCollection, size_ReturnsOneForSingleControl)
{
	forms::EarlyBoundControlCollection obj{nullCtrl};

	EXPECT_EQ(1, obj.size());
}

TEST(EarlyBoundControlCollection, size_ReturnsTwoForTwoControls)
{
	forms::EarlyBoundControlCollection obj{nullCtrl, nullCtrl};

	EXPECT_EQ(2, obj.size());
}

TEST(EarlyBoundControlCollection, size_ReturnsOneForCollectionContainingSingleControl)
{
	forms::EarlyBoundControlCollection hasOne{nullCtrl};
	forms::EarlyBoundControlCollection obj{
		&hasOne
	};

	EXPECT_EQ(1, obj.size());
}

TEST(EarlyBoundControlCollection, size_ReturnsTwoForCollectionContainingTwoControls)
{
	forms::EarlyBoundControlCollection hasTwo{nullCtrl, nullCtrl};
	forms::EarlyBoundControlCollection obj{
		&hasTwo
	};

	EXPECT_EQ(2, obj.size());
}

TEST(EarlyBoundControlCollection, size_ReturnsSumOfTwoCollections)
{
	forms::EarlyBoundControlCollection hasOne{nullCtrl};
	forms::EarlyBoundControlCollection hasTwo{nullCtrl, nullCtrl};
	forms::EarlyBoundControlCollection obj{&hasOne, &hasTwo};

	EXPECT_EQ(3, obj.size());
}

TEST(EarlyBoundControlCollection, size_ReturnsSumOfControlsAndCollections)
{
	forms::EarlyBoundControlCollection hasThree{nullCtrl, nullCtrl, nullCtrl};
	forms::EarlyBoundControlCollection obj{
		nullCtrl,
		&hasThree,
		nullCtrl
	};

	EXPECT_EQ(5, obj.size());
}

TEST(EarlyBoundControlCollection, size_SupportsLabelledControlPair)
{
	forms::LabelledControlPair<forms::LabelControl> ctrl{42, 43};
	forms::EarlyBoundControlCollection obj{
		&ctrl
	};

	EXPECT_EQ(2, obj.size());
}

TEST(EarlyBoundControlCollection, size_SupportsValidatedControlTriplet)
{
	forms::ValidatedControlTriplet<forms::LabelControl> ctrl{42, 43, 44};
	forms::EarlyBoundControlCollection obj{
		&ctrl
	};

	EXPECT_EQ(3, obj.size());
}

TEST(EarlyBoundControlCollection, size_SupportsPanelControl)
{
	struct : forms::PanelControl {
		forms::EarlyBoundControlCollection allControls() { 
			return {nullCtrl, nullCtrl};
		}
	} panel;
	
	forms::EarlyBoundControlCollection obj{
		&panel
	};

	EXPECT_EQ(2, obj.size());
}

TEST(EarlyBoundControlCollection, size_SupportsPanelOfLabelledControlPair)
{
	struct : forms::PanelControl {
		forms::LabelledControlPair<forms::LabelControl> Field{42, 43};

		forms::EarlyBoundControlCollection allControls() { 
			return {&this->Field};
		}
	} panel;
	
	forms::EarlyBoundControlCollection obj{
		&panel
	};

	EXPECT_EQ(2, obj.size());
}

TEST(EarlyBoundControlCollection, size_SupportsPanelOfValidatedControlTriplet)
{
	struct : forms::PanelControl {
		forms::ValidatedControlTriplet<forms::LabelControl> Ctrl{42, 43, 44};
		forms::EarlyBoundControlCollection allControls() { 
			return { &this->Ctrl };
		};
	} panel;
	
	forms::EarlyBoundControlCollection obj{
		&panel
	};

	EXPECT_EQ(3, obj.size());
}

TEST(EarlyBoundControlCollection, size_SupportsPanelOfMultipleControls)
{
	struct : forms::PanelControl {
		forms::LabelControl Ctrl1 {1};
		forms::LabelledControlPair<forms::LabelControl> Ctrl2{2, 3};
		forms::ValidatedControlTriplet<forms::LabelControl> Ctrl3{5, 6, 7};

		forms::EarlyBoundControlCollection allControls() {
			return { &this->Ctrl1, &this->Ctrl2, &this->Ctrl3 };
		};
	} panel;
	
	forms::EarlyBoundControlCollection obj{
		&panel
	};

	EXPECT_EQ(1 + 2 + 3, obj.size());
}
