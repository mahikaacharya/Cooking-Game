#include "BreadRecipe.h"

QString scienceBread = "Bread is a baked food product made from water, flour, and often yeast."
                       " It is a staple food across the world, particularly in Europe and the"
                       " Middle East. Throughout recorded history and around the world, it has"
                       " been an important part of many cultures' diets. It is one of the oldest"
                       " human-made foods, having been of significance since the dawn of agriculture,"
                       " and plays an essential role in both religious rituals and secular culture."
                       " \n\nBread may be leavened by naturally occurring microbes (e.g. sourdough),"
                       " chemicals (e.g. baking soda), industrially produced yeast, or high-pressure"
                       " aeration, which creates the gas bubbles that fluff up bread. Bread may also"
                       " be unleavened. In many countries, mass-produced bread often contains additives"
                       " to improve flavor, texture, color, shelf life, nutrition, and ease of production."
                       "\n\nFrom Wikipedia";

BreadRecipe::BreadRecipe() : Recipe("Bread", scienceBread) {

    addIngredient(Ingredient("Flour", "g", "650",
                             {100.0f, 100.0f, 1200.0f, 1200.0f},
                             {
                                 {Level::CriticalLow,  "Less than 100g is too small to realistically measure."},
                                 {Level::Low,          "Small batch: might dry out too fast in the oven."},
                                 {Level::Good,         "Standard batch size: ideal for gluten development."},
                                 {Level::High,         "Large batch: ensure your mixing container is large enough!"},
                                 {Level::CriticalHigh, "Over 1200g: exceeds home bakery capacity."}
                             }));

    addIngredient(Ingredient("Water", "%", "422",
                             {50.0f, 60.0f, 70.0f, 80.0f},
                             {
                                 {Level::CriticalLow,  "0-50%: can't form gluten. Damp flour at best."},
                                 {Level::Low,          "50-60%: very stiff and dense dough."},
                                 {Level::Good,         "60-70%: good hydration. Nice bread."},
                                 {Level::High,         "70-80%: sticky dough, good for focaccia."},
                                 {Level::CriticalHigh, "80%+: too wet to handle. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Yeast", "%", "8",
                             {0.5f, 1.0f, 1.5f, 2.5f},
                             {
                                 {Level::CriticalLow,  "0-0.5%: won't rise at all. Critical failure."},
                                 {Level::Low,          "0.5-1%: slow rise, more complex flavor."},
                                 {Level::Good,         "1-1.5%: standard, good rise."},
                                 {Level::High,         "1.5-2.5%: rises too fast, sour yeasty smell."},
                                 {Level::CriticalHigh, "2.5%+: inedible. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Sugar", "%", "52",
                             {0.0f, 4.0f, 12.0f, 16.0f},
                             {
                                 {Level::CriticalLow,  "No sugar: slower rise, very savory."},
                                 {Level::Low,          "0-4%: slower rise, more savory bread."},
                                 {Level::Good,         "4-12%: sweeter bread, better rise."},
                                 {Level::High,         "12-16%: tastes more like a pastry."},
                                 {Level::CriticalHigh, "16%+: sugar absorbs too much water. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Salt", "%", "7",
                             {0.0f, 0.0f, 2.0f, 5.0f},
                             {
                                 {Level::CriticalLow,  "No salt: bland but edible."},
                                 {Level::Low,          "0-2%: good, standard salt level."},
                                 {Level::Good,         "0-2%: good flavor balance."},
                                 {Level::High,         "2-5%: metallic taste, reduced rise."},
                                 {Level::CriticalHigh, "5%+: inedible. Critical failure."}
                             }
                             ));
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

QString BreadRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                   const QStringList& warnings) const {
    // check for any critical failures first
    for (auto it = results.begin(); it != results.end(); ++it)
        if (it.value().isCritical())
            return "Critical failure — your bread couldn't form properly.";

    if (!warnings.isEmpty())
        return "Your bread will have some issues based on ingredient interactions.";

    // check specific combos for more descriptive outcomes
    if (results.value("Water").level == Level::High)
        return "Wet dough — you've made something closer to focaccia or ciabatta.";
    if (results.value("Sugar").level == Level::High)
        return "Sweet bread — closer to a pastry than a traditional loaf.";

    return "Great ratios — you should get a well-risen, flavorful loaf!";
}
