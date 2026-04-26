/**
 * @file BreadRecipe.cpp
 * @brief Handles the specific culinary science of bread, including hydration
 * levels, yeast activity moderation by sugar, and fermentation inhibition by salt.
 * AI was used in this section.
 *
 * @author Mahika Acharya
 * @version 04.19.2026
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
                             {150.0f, 300.0f, 700.0f, 900.0f},
                             {
                                 {Level::CriticalLow,  "Under 150g: far too little flour to build any gluten network. The dough has no structural foundation."},
                                 {Level::Low,          "150-300g: small batch. Gluten development is possible but the yield will be very small."},
                                 {Level::Good,         "300-700g: ideal range for home baking. Gluten develops well at this scale."},
                                 {Level::High,         "700-900g: large batch. Make sure your bowl and oven can handle this volume."},
                                 {Level::CriticalHigh, "Over 900g: exceeds home kitchen capacity. Gluten development becomes inconsistent at this scale."}
                             }));

    addIngredient(Ingredient("Water", "g", "325",
                             {100.0f, 200.0f, 450.0f, 600.0f},
                             {
                                 {Level::CriticalLow,  "Under 100g: critically dry. Glutenin and gliadin proteins cannot bond without enough water to act as a plasticizer."},
                                 {Level::Low,          "100-200g: stiff, dense dough. Gluten forms but is too tight to trap CO2 bubbles effectively."},
                                 {Level::Good,         "200-450g: ideal hydration. Water activates gluten proteins and gives yeast the moisture it needs to ferment."},
                                 {Level::High,         "450-600g: very wet dough. Gluten network is loose — good for open-crumb breads like ciabatta or focaccia."},
                                 {Level::CriticalHigh, "Over 600g: dough is essentially a batter. Gluten strands are too diluted to hold gas bubbles. Critical failure."}
                             }));

    addIngredient(Ingredient("Yeast", "g", "7",
                             {0.5f, 3.0f, 12.0f, 18.0f},
                             {
                                 {Level::CriticalLow,  "Under 0.5g: essentially no leavening. Without yeast there is no fermentation and no CO2 to make the bread rise."},
                                 {Level::Low,          "0.5-3g: very slow fermentation. The bread will eventually rise but takes much longer and produces a denser crumb."},
                                 {Level::Good,         "3-12g: standard yeast range. Produces reliable CO2 output and good gluten expansion within normal proofing times."},
                                 {Level::High,         "12-18g: too much yeast causes rapid over-fermentation. The gluten structure can't keep up and collapses."},
                                 {Level::CriticalHigh, "Over 18g: extreme over-fermentation. Bread smells strongly of alcohol, collapses, and is inedible. Critical failure."}
                             }));

    addIngredient(Ingredient("Sugar", "g", "30",
                             {0.1f, 10.0f, 60.0f, 90.0f},
                             {
                                 {Level::CriticalLow,  "No sugar: yeast must rely solely on flour starches for food. Rise is slower and flavor is very plain."},
                                 {Level::Low,          "Under 10g: minimal sugar. Fermentation is slower but produces a more complex, savory flavor profile."},
                                 {Level::Good,         "10-60g: ideal sugar range. Provides direct food for yeast, accelerates CO2 production, and adds mild sweetness."},
                                 {Level::High,         "60-90g: high sugar creates osmotic stress on yeast cells, drawing out water and slowing fermentation."},
                                 {Level::CriticalHigh, "Over 90g: sugar concentration is so high it dehydrates yeast through osmosis. Fermentation stops completely. Critical failure."}
                             }));

    addIngredient(Ingredient("Salt", "g", "10",
                             {0.1f, 5.0f, 15.0f, 25.0f},
                             {
                                 {Level::CriticalLow,  "No salt: gluten network is weak and slack without salt to tighten protein bonds. Bread tastes completely bland."},
                                 {Level::Low,          "Under 5g: slightly under-seasoned. Gluten is somewhat weaker than optimal but bread is still edible."},
                                 {Level::Good,         "5-15g: ideal salt range. Salt strengthens gluten by tightening protein bonds and moderates yeast activity for an even rise."},
                                 {Level::High,         "15-25g: excess salt begins to inhibit yeast enzymatic activity. Rise is reduced and a metallic taste develops."},
                                 {Level::CriticalHigh, "Over 25g: salt concentration creates osmotic pressure that kills yeast cells outright. Bread will not rise. Critical failure."}
                             }));
}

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

    float flour = ratios.value("Flour", 0.0f);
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
        warnings << "The bowl is empty! Bread requires flour, water, and yeast at minimum to begin fermentation.";
        return warnings;
    }

    if (presentCount == 1) {
        if (flourRaw > 0.1f)
            warnings << "You have flour, but it is just a pile of starch. Water is needed to hydrate glutenin and gliadin into gluten, and yeast is needed to ferment and produce CO2.";
        else if (waterRaw > 0.1f)
            warnings << "Water alone cannot build structure. It needs flour proteins to hydrate and form the gluten network that gives bread its chew.";
        else if (yeastRaw > 0.1f)
            warnings << "Yeast is alive but has no food or moisture. It needs the starches in flour and water to begin fermentation and produce CO2.";
        else if (sugarRaw > 0.1f)
            warnings << "Sugar feeds yeast, but there is no yeast or flour here yet. Add the structural ingredients first.";
        else if (saltRaw > 0.1f)
            warnings << "Salt controls fermentation and tightens gluten, but you have neither gluten nor yeast yet. Add flour, water, and yeast first.";
        return warnings;
    }

    // Missing ingredient warnings
    if (flourRaw > 0.1f && waterRaw <= 0.1f && yeastRaw <= 0.1f)
        warnings << "Missing both water and yeast: flour has no moisture to hydrate its proteins and no biological agent to leaven it. You have raw starch.";
    else if (flourRaw > 0.1f && waterRaw <= 0.1f)
        warnings << "Missing water: without moisture the glutenin and gliadin proteins in flour cannot bond to form gluten. The dough will not come together.";
    else if (flourRaw > 0.1f && yeastRaw <= 0.1f)
        warnings << "Missing yeast: without a leavening agent there is no CO2 production. The bread will bake into a dense, flat cracker with no rise.";

    if (waterRaw > 0.1f && yeastRaw > 0.1f && flourRaw <= 0.1f)
        warnings << "Missing flour: yeast and water without flour is just a cloudy liquid. There are no starches to ferment and no proteins to form structure.";

    if (saltRaw <= 0.1f)
        warnings << "Missing salt: salt is critical for tightening the gluten network and moderating yeast speed. Without it the dough will be slack and the flavor flat.";

    // Water + Flour interactions
    if (waterRaw > 0.1f && flourRaw > 0.1f) {
        if (water > 600.0f)
            warnings << "Critical hydration: at this water level the dough is a batter. Gluten strands are too diluted to trap CO2 and the bread cannot hold its shape.";
        else if (water > 450.0f)
            warnings << "High hydration: very sticky and hard to handle. The open gluten network is great for ciabatta or focaccia but difficult to shape into a standard loaf.";
        else if (water < 200.0f)
            warnings << "Low hydration: the dough is too stiff for yeast to move through. CO2 bubbles can't expand freely and the crumb will be very tight and dense.";
        else if (water >= 200.0f && water <= 450.0f && flour >= 300.0f && flour <= 700.0f)
            warnings << "Good hydration ratio: water and flour are well balanced for gluten development and yeast activity.";
    }

    // Sugar + Yeast interactions
    if (yeastRaw > 0.1f) {
        if (sugar > 90.0f)
            warnings << "Critical sugar overload: osmotic pressure from this much sugar draws water out of yeast cells through their membranes. The yeast dehydrates and fermentation stops completely.";
        else if (sugar > 60.0f && yeast > 12.0f)
            warnings << "High sugar + high yeast: rapid over-fermentation. The yeast consumes sugar too fast, produces excess CO2 and alcohol, and the gluten collapses before baking.";
        else if (sugar > 60.0f && yeast < 3.0f)
            warnings << "High sugar + low yeast: the high osmotic environment from sugar weakens the already sparse yeast population. Very poor fermentation and rise.";
        else if (sugarRaw > 0.1f && sugar < 10.0f && yeast < 3.0f)
            warnings << "Low sugar + low yeast: both the food supply and the biological agent are insufficient. Fermentation will be extremely slow and incomplete.";
        else if (sugar >= 10.0f && sugar <= 60.0f && yeast >= 3.0f && yeast <= 12.0f)
            warnings << "Good sugar and yeast balance: yeast has adequate food without osmotic stress. Expect a reliable, even fermentation.";
    }

    // Salt interactions
    if (saltRaw > 0.1f) {
        if (salt > 25.0f && yeastRaw > 0.1f)
            warnings << "Critical salt: this concentration creates osmotic pressure that ruptures yeast cell membranes. The yeast is dead and the bread will not rise at all.";
        else if (salt > 15.0f && yeastRaw > 0.1f)
            warnings << "High salt + yeast: excess salt inhibits the enzymes yeast uses to break down sugars. Fermentation slows dramatically and rise is poor.";
        else if (salt > 15.0f && waterRaw > 0.1f && water < 200.0f)
            warnings << "High salt + low water: salt draws out what little moisture exists in the dough. The result is extremely tough and over-seasoned.";
        else if (salt >= 5.0f && salt <= 15.0f && yeastRaw > 0.1f)
            warnings << "Good salt level with yeast: salt is moderating yeast activity at a healthy rate, producing a steady and controlled rise.";
    }

    // Three-way interactions
    if (water > 450.0f && sugar > 60.0f && yeast > 12.0f)
        warnings << "High water + high sugar + high yeast: perfect storm for catastrophic over-fermentation. The gluten network drowns in liquid while the yeast over-produces CO2. Structural collapse is certain.";
    else if (water < 200.0f && sugar > 60.0f && yeast < 3.0f)
        warnings << "Low water + high sugar + low yeast: the dough is stiff, the yeast is osmotically stressed, and there is not enough biological activity. The result will be an extremely dense, sticky, under-risen loaf.";
    else if (water > 450.0f && flourRaw > 0.1f && saltRaw <= 0.1f)
        warnings << "Wet dough with no salt: without salt to tighten the gluten network the already loose wet dough has no structural integrity. The bread will spread flat.";

    return warnings;
}

// Determines final outcome of bread
QString BreadRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                   const QStringList& warnings) const
{
    for (auto it = results.begin(); it != results.end(); ++it)
        if (it.value().isCritical())
            return "Critical failure — your bread couldn't form properly.";

    QStringList goodThings;
    QStringList badThings;

    if (results.value("Flour").level  == Level::Good) goodThings << "flour amount";
    if (results.value("Water").level  == Level::Good) goodThings << "hydration level";
    if (results.value("Yeast").level  == Level::Good) goodThings << "yeast quantity";
    if (results.value("Sugar").level  == Level::Good) goodThings << "sugar balance";
    if (results.value("Salt").level   == Level::Good) goodThings << "salt level";

    if (results.value("Water").level  == Level::High)
        badThings << "water is high — expect a very sticky, wet dough";
    if (results.value("Water").level  == Level::Low)
        badThings << "water is low — dough will be stiff and dense";
    if (results.value("Yeast").level  == Level::High)
        badThings << "yeast is high — bread may over-ferment and collapse";
    if (results.value("Yeast").level  == Level::Low)
        badThings << "yeast is low — expect a slow, dense rise";
    if (results.value("Sugar").level  == Level::High)
        badThings << "sugar is high — bread will taste more like a pastry";
    if (results.value("Sugar").level  == Level::Low)
        badThings << "sugar is low — rise will be slower and flavor more savory";
    if (results.value("Salt").level   == Level::High)
        badThings << "salt is high — may inhibit yeast and give a metallic taste";
    if (results.value("Salt").level   == Level::Low)
        badThings << "could use more salt for gluten strength and flavor";

    if (!warnings.isEmpty() && goodThings.isEmpty())
        return "Needs work — check the science notes for what to fix.";

    if (results.value("Water").level == Level::High && goodThings.size() >= 3)
        return "Wet dough — you've made something closer to focaccia or ciabatta. Check the science notes.";
    if (results.value("Sugar").level == Level::High && goodThings.size() >= 3)
        return "Sweet bread — closer to a pastry than a traditional loaf.";

    if (goodThings.size() >= 4 && badThings.isEmpty())
        return "Great ratios — you should get a well-risen, flavorful loaf!";

    if (!goodThings.isEmpty() && !badThings.isEmpty())
        return "Solid bread — your " + goodThings.join(", ") +
               " are spot on, but " + badThings.join(" and ") + ".";

    if (!goodThings.isEmpty())
        return "Good effort! Your " + goodThings.join(", ") + " are well measured.";

    return "Bread will be edible but needs adjustment — check the breakdown above.";
}
