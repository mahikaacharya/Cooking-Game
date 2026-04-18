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
                                             const QMap<QString, float>& ratios,
                                             const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;

    float flourRaw = inputs.value("Flour", 0.0f);
    float waterRaw = inputs.value("Water", 0.0f);
    float yeastRaw = inputs.value("Yeast", 0.0f);
    float sugarRaw = inputs.value("Sugar", 0.0f);
    float saltRaw  = inputs.value("Salt",  0.0f);

    float water = ratios.value("Water", 0.0f);
    float yeast = ratios.value("Yeast", 0.0f);
    float sugar = ratios.value("Sugar", 0.0f);
    float salt  = ratios.value("Salt",  0.0f);

    int presentCount = 0;
    if (flourRaw > 0.1f) presentCount++;
    if (waterRaw > 0.1f) presentCount++;
    if (yeastRaw > 0.1f) presentCount++;
    if (sugarRaw > 0.1f) presentCount++;
    if (saltRaw  > 0.1f) presentCount++;

    if (presentCount == 0) {
        warnings << "The bowl is empty! Bread requires a combination of flour, water, and yeast to begin fermentation.";
        return warnings;
    }

    if (presentCount == 1) {
        if (flourRaw > 0.1f) {
            warnings << "You have flour, but it's just a pile of starch. You need water to hydrate the proteins into gluten and yeast to provide life!";
        } else if (waterRaw > 0.1f) {
            warnings << "You have water, but nothing to hydrate. Add flour to begin building a protein network.";
        } else if (yeastRaw > 0.1f) {
            warnings << "The yeast is ready but has no food! It needs the starches in flour and moisture from water to begin fermentation.";
        } else if (sugarRaw > 0.1f) {
            warnings << "You've added sugar, which feeds the yeast, but there is no biological life in the bowl yet. Add yeast and flour!";
        } else if (saltRaw > 0.1f) {
            warnings << "You've added salt, which controls fermentation and tightens gluten, but you have neither yeast nor gluten yet!";
        }
        return warnings;
    }

    if (flourRaw > 0 && waterRaw <= 0)
        warnings << "Missing Water: Glutenin and gliadin cannot bond to form gluten without water. You just have wet powder.";
    if (flourRaw > 0 && yeastRaw <= 0)
        warnings << "Missing Yeast: No biological leavening. Without CO2 production, your bread will be a dense brick.";
    if (saltRaw <= 0)
        warnings << "Missing Salt: Salt tightens the gluten network and controls yeast growth. Expect a bland, slack dough.";



    if (water > 80.0f)
        warnings << "Critical Hydration: The dough is essentially a batter. The starch cannot absorb this much liquid.";
    else if (water < 60.0f)
        warnings << "Low Hydration: The dough is too stiff for the yeast to move easily. Expect a very dense crumb.";

    if (salt > 5.0f && yeastRaw > 0)
        warnings << "Yeast Death: High salt concentration creates osmotic pressure that kills yeast cells.";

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
