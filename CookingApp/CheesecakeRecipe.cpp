#include "CheesecakeRecipe.h"

QString scienceCheesecake = "Cheesecake is a dessert made with a soft fresh cheese (typically"
                            " cottage cheese, cream cheese, quark or ricotta), eggs, and sugar."
                            " It may have a crust or base made from crushed cookies (or digestive"
                            " biscuits), graham crackers, pastry, or sometimes sponge cake."
                            " Cheesecake is known for its rich, creamy flavor and smooth texture. It"
                            " may be baked or unbaked and is usually served chilled.\n\nVanilla,"
                            " spices, lemon, chocolate, pumpkin, or other flavors may be added to the"
                            " main cheese layer. Additional flavors and visual appeal may be added by"
                            " topping the finished dessert with fruit, whipped cream, nuts, cookies,"
                            " fruit sauce, chocolate syrup, or other ingredients.\n\nFrom Wikipedia.";

CheesecakeRecipe::CheesecakeRecipe() : Recipe("Cheesecake", scienceCheesecake) {

    addIngredient(Ingredient("Cream Cheese", "g", "500",
                             {225.0f, 225.0f, 2000.0f, 2000.0f},
                             {
                                 {Level::CriticalLow,  "Under 225g: too small to measure other ingredients."},
                                 {Level::Low,          "Small batch."},
                                 {Level::Good,         "225-2000g: good base amount."},
                                 {Level::High,         "Large batch, getting close to limit."},
                                 {Level::CriticalHigh, "Over 2000g: more than 10 blocks of cream cheese. Critical failure."}
                             }));

    addIngredient(Ingredient("Sugar", "g", "150",
                             {0.1f, 55.0f, 175.0f, 200.0f},
                             {
                                 {Level::CriticalLow,  "No sugar: why make a cake without sugar?"},
                                 {Level::Low,          "Under 55g: eggs may set incorrectly."},
                                 {Level::Good,         "55-175g: good flavor and protein interaction."},
                                 {Level::High,         "175-200g: very sweet but structure intact."},
                                 {Level::CriticalHigh, "Over 200g: too loose, far too sweet. Critical failure."}
                             }));

    addIngredient(Ingredient("Cream", "g", "125",
                             {0.1f, 45.0f, 150.0f, 200.0f},
                             {
                                 {Level::CriticalLow,  "No cream: very dense without it."},
                                 {Level::Low,          "Under 45g: not very creamy, can be dense."},
                                 {Level::Good,         "45-150g: good texture and density."},
                                 {Level::High,         "150-200g: very runny, trouble setting."},
                                 {Level::CriticalHigh, "Over 200g: too soupy, doesn't set. Critical failure."}
                             }));

    addIngredient(Ingredient("Eggs", "g", "125",
                             {0.1f, 35.0f, 150.0f, 200.0f},
                             {
                                 {Level::CriticalLow,  "No eggs: not enough protein to set. Critical failure."},
                                 {Level::Low,          "Under 35g: may not set properly."},
                                 {Level::Good,         "35-150g: good texture and setting."},
                                 {Level::High,         "150-200g: rubbery but still edible."},
                                 {Level::CriticalHigh, "Over 200g: sweet quiche, not cheesecake. Critical failure."}
                             }));
}

QStringList CheesecakeRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                                  const QMap<QString, float>& ratios,
                                                  const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;

    float creamCheeseRaw = inputs.value("Cream Cheese", 0.0f);
    float sugarRaw       = inputs.value("Sugar",        0.0f);
    float creamRaw       = inputs.value("Cream",        0.0f);
    float eggsRaw        = inputs.value("Eggs",         0.0f);

    float sugar = ratios.value("Sugar", 0.0f);
    float cream = ratios.value("Cream", 0.0f);
    float eggs  = ratios.value("Eggs",  0.0f);

    int presentCount = 0;
    if (creamCheeseRaw > 0.1f) presentCount++;
    if (sugarRaw       > 0.1f) presentCount++;
    if (creamRaw       > 0.1f) presentCount++;
    if (eggsRaw        > 0.1f) presentCount++;

    if (presentCount == 0) {
        warnings << "The bowl is empty! A cheesecake needs cream cheese, eggs, sugar, and cream.";
        return warnings;
    }

    if (presentCount == 1) {
        if (creamCheeseRaw > 0.1f)
            warnings << "Cream cheese alone won't set into a cheesecake. It needs eggs for protein coagulation and sugar for sweetness and structure.";
        else if (sugarRaw > 0.1f)
            warnings << "Sugar alone won't make a cheesecake. It needs cream cheese as the base and eggs to set the structure.";
        else if (creamRaw > 0.1f)
            warnings << "Cream alone will stay liquid. It needs cream cheese for structure and eggs to set it.";
        else if (eggsRaw > 0.1f)
            warnings << "Eggs alone will just scramble in the oven. They need cream cheese to create the cheesecake base.";
        return warnings;
    }

    // ── Missing ingredient warnings ───────────────────────────────────────
    if (creamCheeseRaw > 0.1f && eggsRaw <= 0.1f && sugarRaw <= 0.1f)
        warnings << "Cream cheese alone won't set. You need eggs for protein coagulation and sugar for structure.";
    else if (creamCheeseRaw > 0.1f && eggsRaw <= 0.1f)
        warnings << "No eggs: eggs are the protein that sets a cheesecake. Without them it will never firm up.";
    else if (creamCheeseRaw > 0.1f && sugarRaw <= 0.1f)
        warnings << "No sugar: cheesecake will taste sour and unpleasant. Sugar also affects how proteins set.";

    if (eggsRaw > 0.1f && creamCheeseRaw <= 0.1f)
        warnings << "No cream cheese: eggs with no cream cheese is just a custard, not a cheesecake.";
    if (creamRaw > 0.1f && creamCheeseRaw <= 0.1f && eggsRaw <= 0.1f)
        warnings << "Cream alone with no cream cheese or eggs: nothing to set this. It will stay liquid.";
    if (creamCheeseRaw > 0.1f && eggsRaw > 0.1f && creamRaw <= 0.1f)
        warnings << "No cream: cheesecake will be very dense and heavy. Cream lightens the texture significantly.";

    // ── Eggs + Sugar (gram thresholds) ───────────────────────────────────
    if (eggsRaw <= 0.1f || sugarRaw <= 0.1f) {
    } else if (eggs > 200.0f && sugar > 175.0f)
    warnings << "High eggs + high sugar: may technically set but result is dense, overly sweet, and not creamy.";
    else if (eggs > 200.0f && sugar < 55.0f)
        warnings << "High eggs + low sugar: proteins over-coagulate without sugar to moderate them. Very rubbery.";
    else if (eggs < 35.0f && sugar > 175.0f)
        warnings << "Low eggs + high sugar: excess sugar interferes with the little protein available. Will not set.";
    else if (eggs < 35.0f && sugar < 55.0f)
        warnings << "Low eggs + low sugar: insufficient protein and wrong sugar ratio. Cheesecake will not set.";

    // ── Cream Cheese + Cream ──────────────────────────────────────────────
    if (creamCheeseRaw <= 0.1f || creamRaw <= 0.1f) {
    } else if (results.value("Cream Cheese").level == Level::CriticalHigh && cream > 150.0f)
    warnings << "Maximum cream cheese + high cream: enormous batch that is too loose. Eggs cannot set this volume.";
    else if (cream > 200.0f)
        warnings << "Critical cream: far too much liquid fat. Will not set regardless of egg count.";
    else if (cream > 150.0f)
        warnings << "High cream: batter is very loose. Will struggle to set without very careful baking.";
    else if (cream < 45.0f)
        warnings << "Low cream: cheesecake will be very dense and greasy without cream to lighten it.";

    // ── Eggs + Cream ──────────────────────────────────────────────────────
    if (eggsRaw <= 0.1f || creamRaw <= 0.1f) {
    } else if (eggs < 35.0f && cream > 150.0f && sugar > 175.0f)
    warnings << "Low eggs + high cream + high sugar: triple threat against setting. Cheesecake will stay liquid.";
    else if (eggs > 200.0f && cream < 45.0f && sugar < 55.0f)
        warnings << "High eggs + low cream + low sugar: maximum rubberiness. Every factor pushes toward over-coagulation.";
    else if (eggs < 35.0f && cream > 150.0f)
        warnings << "Low eggs + high cream: too much liquid for the available protein. Cheesecake stays runny.";
    else if (eggs > 200.0f && cream < 45.0f)
        warnings << "High eggs + low cream: proteins over-set with no cream to soften them. Rubbery and dense.";

    // ── Sugar + Cream ─────────────────────────────────────────────────────
    if (sugarRaw <= 0.1f || creamRaw <= 0.1f) {
    } else if (sugar > 175.0f && cream > 150.0f)
    warnings << "High sugar + high cream: batter is very loose and very sweet. Structure is at serious risk.";
    else if (sugar < 55.0f && cream > 150.0f)
        warnings << "Low sugar + high cream: watery batter with insufficient sugar to help protein coagulation.";

    // ── Positive confirmation ─────────────────────────────────────────────
    if (eggsRaw > 0.1f && sugarRaw > 0.1f && creamRaw > 0.1f
        && eggs >= 35.0f && eggs <= 150.0f
        && sugar >= 55.0f && sugar <= 175.0f
        && cream >= 45.0f && cream <= 150.0f)
        warnings << "Eggs, sugar, and cream are all in the ideal range: protein coagulation should be just right.";

    return warnings;
}

QString CheesecakeRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                           const QStringList& warnings) const {
    for (auto it = results.begin(); it != results.end(); ++it)
        if (it.value().isCritical())
            return "Critical failure — your cheesecake won't set properly.";

    if (!warnings.isEmpty())
        return "Your cheesecake will have some texture or setting issues.";

    if (results.value("Eggs").level == Level::High)
        return "Dense, rubbery cheesecake — still edible but not ideal texture.";
    if (results.value("Cream").level == Level::High)
        return "Very creamy but may struggle to set fully — chill it longer.";

    return "Perfect cheesecake — great texture, set, and flavor balance!";
}
