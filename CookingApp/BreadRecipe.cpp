#include "BreadRecipe.h"

BreadRecipe::BreadRecipe() : Recipe("Bread", "Gluten Development") {

    addIngredient(Ingredient("Water", "%", {50.0f, 60.0f, 70.0f, 80.0f}, {
        {Level::CriticalLow,  "0-50%: can't form gluten. Damp flour at best."},
        {Level::Low,          "50-60%: very stiff and dense dough."},
        {Level::Good,         "60-70%: good hydration. Nice bread."},
        {Level::High,         "70-80%: sticky dough, good for focaccia."},
        {Level::CriticalHigh, "80%+: too wet to handle. Critical failure."}
    }));

    addIngredient(Ingredient("Sugar", "%", {15.0f, 25.0f, 35.0f, 40.0f}, {
        {Level::CriticalLow,  "0-15%: why make a cake with no sugar?"},
        {Level::Low,          "15-25%: eggs may set incorrectly, cake won't be light enough."},
        {Level::Good,         "25-35%: good flavor and proper protein interaction."},
        {Level::High,         "35-40%: very sweet but structure could still be intact."},
        {Level::CriticalHigh, "40%+: too loose, far too sweet. Critical failure."}
    }));

    addIngredient(Ingredient("Yeast", "%", {0.5f, 1.0f, 1.5f, 2.5f}, {
        {Level::CriticalLow,  "0-0.5%: won't rise at all. Critical failure."},
        {Level::Low,          "0.5-1%: slow rise, more complex flavor."},
        {Level::Good,         "1-1.5%: standard, good rise."},
        {Level::High,         "1.5-2.5%: rises too fast, sour yeasty smell."},
        {Level::CriticalHigh, "2.5%+: inedible. Critical failure."}
    }));

    addIngredient(Ingredient("Salt", "%", {0.0f, 0.0f, 2.0f, 5.0f}, {
        {Level::CriticalLow,  "No salt: bland but edible"},
        {Level::Low,          "0-2%: good, standard salt level"},
        {Level::Good,         "0-2%: good flavor balance"},
        {Level::High,         "2-5%: metallic taste, reduced rise."},
        {Level::CriticalHigh, "5%+: inedible. Critical failure."}
    }));

}
