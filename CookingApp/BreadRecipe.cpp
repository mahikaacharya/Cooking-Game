#include "BreadRecipe.h"

QString science = "Gluten forms when glutenin molecules cross-link via disulfide bonds "
                  "to form a submicroscopic network attached to gliadin, which contributes "
                  "viscosity (thickness) and extensibility to the mix. If this dough is leavened "
                  "with yeast, fermentation produces carbon dioxide bubbles, which, trapped by the "
                  "gluten network, cause the dough to rise. Baking coagulates the gluten, which, "
                  "along with starch, stabilizes the shape of the final product. Gluten content has "
                  "been implicated as a factor in the staling of bread, possibly because it binds water "
                  "through hydration.\n\nThe formation of gluten affects the texture of the baked goods."
                  " Gluten's attainable elasticity is proportional to its content of glutenins with low "
                  "molecular weights, as this portion contains the preponderance of the sulfur atoms "
                  "responsible for the cross-linking in the gluten network. Using flour with "
                  "higher gluten content leads to chewier doughs such as those found in pizza and bagels, "
                  "while using flour with less gluten content yields tender baked goods such as pastry "
                  "products.\n\nGenerally, bread flours are high in gluten (hard wheat); pastry flours have "
                  "a lower gluten content. Kneading promotes the formation of gluten strands and cross-links, "
                  "creating baked products that are chewier (as opposed to more brittle or crumbly). The \"chewiness\""
                  " increases as the dough is kneaded for longer. An increased moisture content in the dough enhances "
                  "gluten development, and very wet doughs left to rise for a long time require no kneading (see "
                  "no-knead bread). Shortening inhibits formation of cross-links and is used, along with diminished water "
                  "and less kneading, when a tender and flaky product, such as a pie crust, is desired."
                  "\n\nFrom Wikipedia";

BreadRecipe::BreadRecipe() : Recipe("Bread", science) {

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
