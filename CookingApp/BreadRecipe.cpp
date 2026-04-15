#include "BreadRecipe.h"

BreadRecipe::BreadRecipe() : Recipe("Bread", "Gluten Development") {

    addIngredient(Ingredient("Flour", "g", {100.0f, 100.0f, 1200.0f, 1200.0f}, {
        {Level::CriticalLow,  "Less than 100g is too small to realistically measure other ingredients."},
        {Level::Low,          "Small batch: results may be inconcistent due to evaporation."},
        {Level::Good,         "Standard batch size: ideal for gluten development."},
        {Level::High,         "Large batchL ensure your mixing container is large enough for expansion.."},
        {Level::CriticalHigh, "Over 1200g: exceeds standard home bakery capacity."}
    }));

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

QString BreadRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                      const QStringList& warnings) const {
    // check for critical failures first
    for (auto it = results.begin(); it != results.end(); ++it)
        if (it.value().isCritical())
            return "Critical failure. Your bread couldn't form properly.";

    if (!warnings.isEmpty())
        return "Your bread will have some issues based on ingredient interactions.";

    // check specific combos for more descriptive outcomes
    if (results.value("Water").level == Level::High)
        return "Wet dough. You've made something closer to focaccia or ciabatta.";
    if (results.value("Sugar").level == Level::High)
        return "Sweet bread. Closer to a pastry than a traditional loaf.";

    return "Great ratios! You should get a well-risen, flavorful loaf!";
}

QStringList BreadRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                           const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;
    float water = inputs.value("Water", 0.0f);
    float yeast  = inputs.value("Yeast", 0.0f);
    float sugar  = inputs.value("Sugar", 0.0f);

    if (water < 60.0f && yeast > 1.5f)
        warnings << "Low water + high yeast: yeast dries out quickly, poor rise.";
    if (water > 70.0f && yeast < 0.5f)
        warnings << "High water + low yeast: soupy dough with no rise.";
    if (sugar > 12.0f && yeast < 1.0f)
        warnings << "High sugar + low yeast: sugar dehydrates yeast, can't ferment.";
    if (sugar > 12.0f && yeast > 1.5f)
        warnings << "High sugar + high yeast: over-fermentation, collapsed structure.";

    return warnings;
}
