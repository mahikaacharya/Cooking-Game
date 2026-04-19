/**
 * @file BreadRecipe.cpp
 * @brief Handles the specific culinary science of bread, including hydration
 * levels, yeast activity moderation by sugar, and fermentation inhibition by salt.
 *
 * @author Mahika Acharya
 * @version 04/19/2026
 */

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

// Constructor for BreadRecipe
BreadRecipe::BreadRecipe() : Recipe("Bread", scienceBread)
{

    addIngredient(Ingredient("Flour", "g", "500",
                             {100.0f, 100.0f, 1200.0f, 1200.0f},
                             {
                                 {Level::CriticalLow,  "Under 100g: too small to realistically measure other ingredients."},
                                 {Level::Low,          "100g: small batch, might dry out fast."},
                                 {Level::Good,         "100-1200g: standard batch size, ideal for gluten development."},
                                 {Level::High,         "Large batch: ensure your mixing container is large enough."},
                                 {Level::CriticalHigh, "Over 1200g: exceeds home bakery capacity."}
                             }));

    addIngredient(Ingredient("Water", "g", "325",
                             {50.0f, 300.0f, 780.0f, 960.0f},
                             {
                                 {Level::CriticalLow,  "Under 50g: can't form gluten. Damp flour at best."},
                                 {Level::Low,          "50-300g: very stiff and dense dough."},
                                 {Level::Good,         "300-780g: good hydration. Nice bread."},
                                 {Level::High,         "780-960g: sticky dough, good for focaccia."},
                                 {Level::CriticalHigh, "Over 960g: too wet to handle. Critical failure."}
                             }));

    addIngredient(Ingredient("Yeast", "g", "7",
                             {0.5f, 5.0f, 15.0f, 25.0f},
                             {
                                 {Level::CriticalLow,  "Under 0.5g: won't rise at all. Critical failure."},
                                 {Level::Low,          "0.5-5g: slow rise, more complex flavor."},
                                 {Level::Good,         "5-15g: standard, good rise."},
                                 {Level::High,         "15-25g: rises too fast, sour yeasty smell."},
                                 {Level::CriticalHigh, "Over 25g: inedible. Critical failure."}
                             }));

    addIngredient(Ingredient("Sugar", "g", "30",
                             {0.1f, 20.0f, 120.0f, 160.0f},
                             {
                                 {Level::CriticalLow,  "No sugar: slower rise, very savory."},
                                 {Level::Low,          "Under 20g: slower rise, more savory bread."},
                                 {Level::Good,         "20-120g: sweeter bread, better rise."},
                                 {Level::High,         "120-160g: tastes more like a pastry."},
                                 {Level::CriticalHigh, "Over 160g: sugar absorbs too much water. Critical failure."}
                             }));

    addIngredient(Ingredient("Salt", "g", "10",
                             {0.1f, 0.1f, 20.0f, 50.0f},
                             {
                                 {Level::CriticalLow,  "No salt: bland but edible."},
                                 {Level::Low,          "Under 20g: good, standard salt level."},
                                 {Level::Good,         "Under 20g: good flavor balance."},
                                 {Level::High,         "20-50g: metallic taste, reduced rise."},
                                 {Level::CriticalHigh, "Over 50g: inedible. Critical failure."}
                             }));
}

// Evaluates chemical and structural interactions in the dough.
QStringList BreadRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                             const QMap<QString, float>& ratios,
                                             const QMap<QString, IngredientResult>& results) const
{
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
    if (flourRaw > 0.1f) {
        presentCount++;
    }
    if (waterRaw > 0.1f) {
        presentCount++;
    }
    if (yeastRaw > 0.1f) {
        presentCount++;
    }
    if (sugarRaw > 0.1f) {
        presentCount++;
    }
    if (saltRaw  > 0.1f) {
        presentCount++;
    }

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

    // Missing ingredient warnings
    if (flourRaw > 0.1f && waterRaw <= 0.1f && yeastRaw <= 0.1f) {
        warnings << "Flour alone is just powder. You need water to hydrate it and yeast to make it rise.";
    } else if (flourRaw > 0.1f && waterRaw <= 0.1f) {
        warnings << "No water: yeast cannot activate without moisture and the dough won't come together.";
    } else if (flourRaw > 0.1f && yeastRaw <= 0.1f) {
        warnings << "No yeast: dough will not rise at all. It will bake into a dense flat cracker.";
    }

    if (waterRaw > 0.1f && yeastRaw > 0.1f && flourRaw <= 0.1f) {
        warnings << "No flour: yeast and water with no flour is just cloudy water, nothing to build structure.";
    }

    if (saltRaw <= 0.1f) {
        warnings << "No salt: bread will taste very bland and the gluten structure will be weaker.";
    }

    //  Water + Flour
    if (waterRaw <= 0.1f || flourRaw <= 0.1f) {
        // - some code -
    } else if (water > 960.0f) {
        warnings << "Critical water: dough is essentially a batter. Gluten cannot form properly.";
    } else if (water > 780.0f) {
        warnings << "High water + flour: very sticky dough, hard to handle. Good for focaccia but tricky otherwise.";
    } else if (water < 300.0f) {
        warnings << "Low water + flour: very stiff dough, gluten won't develop well. Consider adding more water.";
    }

    //  Sugar + Yeast
    if (yeastRaw <= 0.1f) {
        // - some code -
    } else if (sugar > 160.0f) {
        warnings << "Critical sugar: so much sugar it pulls water away from yeast completely, fermentation stops.";
    } else if (sugar > 120.0f && yeast > 15.0f) {
        warnings << "High sugar + high yeast: over-fermentation guaranteed. Expect sour smell and collapsed structure.";
    } else if (sugar > 120.0f && yeast < 5.0f) {
        warnings << "High sugar + low yeast: sugar absorbs water and dehydrates yeast, yeast can't ferment.";
    } else if (sugarRaw > 0.1f && sugar < 20.0f && yeast < 5.0f) {
        warnings << "Low sugar + low yeast: insufficient fermentation, very poor rise, dense loaf.";
    }

    //  Salt interactions
    if (saltRaw <= 0.1f) {
        // - some code -
    } else if (salt > 50.0f && yeastRaw > 0.1f) {
        warnings << "Critical salt + yeast: salt at this level kills yeast outright. The bread will not rise.";
    } else if (salt > 20.0f && yeastRaw > 0.1f) {
        warnings << "High salt + yeast: salt at this level inhibits yeast activity, expect reduced rise.";
    } else if (salt > 20.0f && waterRaw > 0.1f && water < 300.0f) {
        warnings << "High salt + low water: salt draws out moisture, dough will be very tough.";
    }

    //  Three-way
    if (water > 780.0f && sugar > 120.0f && yeast > 15.0f) {
        warnings << "High water + high sugar + high yeast: perfect storm for over-fermentation and collapse.";
    } else if (water < 300.0f && sugar > 120.0f && yeast < 5.0f) {
        warnings << "Low water + high sugar + low yeast: triple threat for a dense, sticky, under-risen loaf.";
    }

    return warnings;
}

// Determines final outcome of bread
QString BreadRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                   const QStringList& warnings) const
{
    for (auto it = results.begin(); it != results.end(); ++it) {
        if (it.value().isCritical()) {
            return "Critical failure — your bread couldn't form properly.";
        }
    }

    if (!warnings.isEmpty()) {
        return "Your bread will have some issues based on ingredient interactions.";
    }

    if (results.value("Water").level == Level::High) {
        return "Wet dough — you've made something closer to focaccia or ciabatta.";
    } else if (results.value("Sugar").level == Level::High) {
        return "Sweet bread — closer to a pastry than a traditional loaf.";
    }

    return "Great ratios — you should get a well-risen, flavorful loaf!";
}
