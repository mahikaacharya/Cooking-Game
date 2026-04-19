/**
 * @file CheesecakeRecipe.cpp
 * @brief Handles the culinary science of cheesecake, evaluating the
 * balance between dairy fats, protein binders, and structural sweeteners.
 *
 * @author Mahika Acharya
 * @version 04/19/2026
 */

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

// Constructor for CheesecakeRecipe
CheesecakeRecipe::CheesecakeRecipe() : Recipe("Cheesecake", scienceCheesecake)
{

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

    addIngredient(Ingredient("Salt", "g", "2",
                             {0.1f, 1.0f, 6.0f, 8.0f},
                             {
                                 {Level::CriticalLow,  "No salt: flavor feels flat and overly sweet."},
                                 {Level::Low,          "Under 1g: slightly underseasoned, sweetness isn't balanced."},
                                 {Level::Good,         "1-6g: enhances sweetness and adds flavor depth. Perfect."},
                                 {Level::High,         "6-8g: noticeably salty for a dessert."},
                                 {Level::CriticalHigh, "Over 8g: far too salty to be a dessert. Critical failure."}
                             }));

    addIngredient(Ingredient("Vanilla Extract", "g", "5",
                             {0.1f, 2.0f, 10.0f, 14.0f},
                             {
                                 {Level::CriticalLow,  "No vanilla: cheesecake will taste flat and one-dimensional."},
                                 {Level::Low,          "Under 2g: barely detectable vanilla, noticeable flavor gap."},
                                 {Level::Good,         "2-10g: warm aromatic vanilla that rounds out the richness."},
                                 {Level::High,         "10-14g: strong vanilla, slightly medicinal but still ok."},
                                 {Level::CriticalHigh, "Over 14g: bitter, soapy, overpowering. Critical failure."}
                             }));
}

// Analyzes interactions like protein coagulation and emulsion stability
QStringList CheesecakeRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                                  const QMap<QString, float>& ratios,
                                                  const QMap<QString, IngredientResult>& results) const
{
    QStringList warnings;

    float creamCheeseRaw = inputs.value("Cream Cheese", 0.0f);
    float sugarRaw       = inputs.value("Sugar",        0.0f);
    float creamRaw       = inputs.value("Cream",        0.0f);
    float eggsRaw        = inputs.value("Eggs",         0.0f);
    float vanillaRaw = inputs.value("Vanilla Extract", 0.0f);
    float saltRaw    = inputs.value("Salt",    0.0f);


    float sugar = ratios.value("Sugar", 0.0f);
    float cream = ratios.value("Cream", 0.0f);
    float eggs  = ratios.value("Eggs",  0.0f);


    int presentCount = 0;
    if (creamCheeseRaw > 0.1f) {
        presentCount++;
    }
    if (sugarRaw       > 0.1f) {
        presentCount++;
    }
    if (creamRaw       > 0.1f) {
        presentCount++;
    }
    if (eggsRaw        > 0.1f) {
        presentCount++;
    }
    if (vanillaRaw > 0.1f) {
        presentCount++;
    }
    if (saltRaw    > 0.1f) {
        presentCount++;
    }

    if (presentCount == 0) {
        warnings << "The bowl is empty! A cheesecake needs cream cheese, eggs, sugar, and cream.";
        return warnings;
    }

    if (presentCount == 1) {
        if (creamCheeseRaw > 0.1f) {
            warnings << "Cream cheese alone won't set into a cheesecake. It needs eggs for protein coagulation and sugar for sweetness and structure.";
        } else if (sugarRaw > 0.1f) {
            warnings << "Sugar alone won't make a cheesecake. It needs cream cheese as the base and eggs to set the structure.";
        } else if (creamRaw > 0.1f) {
            warnings << "Cream alone will stay liquid. It needs cream cheese for structure and eggs to set it.";
        } else if (eggsRaw > 0.1f) {
            warnings << "Eggs alone will just scramble in the oven. They need cream cheese to create the cheesecake base.";
        } else if (vanillaRaw > 0.1f) {
            warnings << "Vanilla alone is just aroma — it needs a full cheesecake base (cream cheese, eggs, sugar).";
        } else if (saltRaw > 0.1f) {
            warnings << "Salt alone cannot form a cheesecake — it only enhances flavor in a full mixture.";
        }
        return warnings;
    }

    // Missing ingredient warnings
    if (creamCheeseRaw > 0.1f && eggsRaw <= 0.1f && sugarRaw <= 0.1f) {
        warnings << "Cream cheese alone won't set. You need eggs for protein coagulation and sugar for structure.";
    } else if (creamCheeseRaw > 0.1f && eggsRaw <= 0.1f) {
        warnings << "No eggs: eggs are the protein that sets a cheesecake. Without them it will never firm up.";
    } else if (creamCheeseRaw > 0.1f && sugarRaw <= 0.1f) {
        warnings << "No sugar: cheesecake will taste sour and unpleasant. Sugar also affects how proteins set.";
    }

    if (eggsRaw > 0.1f && creamCheeseRaw <= 0.1f) {
        warnings << "No cream cheese: eggs with no cream cheese is just a custard, not a cheesecake.";
    }
    if (creamRaw > 0.1f && creamCheeseRaw <= 0.1f && eggsRaw <= 0.1f) {
        warnings << "Cream alone with no cream cheese or eggs: nothing to set this. It will stay liquid.";
    }
    if (creamCheeseRaw > 0.1f && eggsRaw > 0.1f && creamRaw <= 0.1f) {
        warnings << "No cream: cheesecake will be very dense and heavy. Cream lightens the texture significantly.";
    }

    // Eggs + Sugar
    if (eggsRaw <= 0.1f || sugarRaw <= 0.1f) {
        // - some code -
    } else if (eggs > 200.0f && sugar > 175.0f) {
        warnings << "High eggs + high sugar: may technically set but result is dense, overly sweet, and not creamy.";
    } else if (eggs > 200.0f && sugar < 55.0f) {
        warnings << "High eggs + low sugar: proteins over-coagulate without sugar to moderate them. Very rubbery.";
    } else if (eggs < 35.0f && sugar > 175.0f) {
        warnings << "Low eggs + high sugar: excess sugar interferes with the little protein available. Will not set.";
    } else if (eggs < 35.0f && sugar < 55.0f) {
        warnings << "Low eggs + low sugar: insufficient protein and wrong sugar ratio. Cheesecake will not set.";
    }

    // Cream Cheese + Cream
    if (creamCheeseRaw <= 0.1f || creamRaw <= 0.1f) {
        // - some code -
    } else if (results.value("Cream Cheese").level == Level::CriticalHigh && cream > 150.0f) {
        warnings << "Maximum cream cheese + high cream: enormous batch that is too loose. Eggs cannot set this volume.";
    } else if (cream > 200.0f) {
        warnings << "Critical cream: far too much liquid fat. Will not set regardless of egg count.";
    } else if (cream > 150.0f) {
        warnings << "High cream: batter is very loose. Will struggle to set without very careful baking.";
    } else if (cream < 45.0f) {
        warnings << "Low cream: cheesecake will be very dense and greasy without cream to lighten it.";
    }

    // Eggs + Cream
    if (eggsRaw <= 0.1f || creamRaw <= 0.1f) {
        // - some code -
    } else if (eggs < 35.0f && cream > 150.0f && sugar > 175.0f) {
        warnings << "Low eggs + high cream + high sugar: triple threat against setting. Cheesecake will stay liquid.";
    } else if (eggs > 200.0f && cream < 45.0f && sugar < 55.0f) {
        warnings << "High eggs + low cream + low sugar: maximum rubberiness. Every factor pushes toward over-coagulation.";
    } else if (eggs < 35.0f && cream > 150.0f) {
        warnings << "Low eggs + high cream: too much liquid for the available protein. Cheesecake stays runny.";
    } else if (eggs > 200.0f && cream < 45.0f) {
        warnings << "High eggs + low cream: proteins over-set with no cream to soften them. Rubbery and dense.";
    }

    // Sugar + Cream
    if (sugarRaw <= 0.1f || creamRaw <= 0.1f) {
        // - some code -
    } else if (sugar > 175.0f && cream > 150.0f) {
        warnings << "High sugar + high cream: batter is very loose and very sweet. Structure is at serious risk.";
    } else if (sugar < 55.0f && cream > 150.0f) {
        warnings << "Low sugar + high cream: watery batter with insufficient sugar to help protein coagulation.";
    }

    // Positive confirmation
    if (eggsRaw > 0.1f && sugarRaw > 0.1f && creamRaw > 0.1f && eggs >= 35.0f && eggs <= 150.0f && sugar >= 55.0f && sugar <= 175.0f && cream >= 45.0f && cream <= 150.0f) {
        warnings << "Eggs, sugar, and cream are all in the ideal range: protein coagulation should be just right.";
    }

    // Vanilla + Flavor interactions
    if (vanillaRaw <= 0.1f && (sugarRaw > 0.1f || creamCheeseRaw > 0.1f)) {
        warnings << "No vanilla: cheesecake tastes flat and one-dimensional without aromatic depth.";
    } else if (vanillaRaw > 14.0f) {
        warnings << "Too much vanilla: overpowering aroma masks the dairy balance.";
    } else if (vanillaRaw > 0.1f) {
        warnings << "Good vanilla: enhances the sweetness and rounds out the cream cheese flavor.";
    }

    if (saltRaw <= 0.1f && (sugarRaw > 0.1f || creamCheeseRaw > 0.1f)) {
        warnings << "No salt: cheesecake tastes overly sweet and flat without salt to balance it.";
    } else if (saltRaw > 8.0f) {
        warnings << "Too much salt: completely disrupts the sweetness balance of the dessert.";
    } else if (saltRaw > 0.1f && saltRaw <= 6.0f) {
        warnings << "Good salt level: balances the sweetness and improves overall flavor clarity.";
    }

    if (vanillaRaw > 0.1f && saltRaw > 0.1f && creamCheeseRaw <= 0.1f) {
        warnings << "Vanilla and salt are flavor enhancers — they need a cream cheese, egg, and sugar base to actually make a cheesecake.";
    }

    return warnings;
}

// Determines outcome of the cheesecake
QString CheesecakeRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                        const QStringList& warnings) const
{

    for (auto it = results.begin(); it != results.end(); ++it) {
        if (it.value().isCritical()) {
            return "Critical failure — your cheesecake won't set properly.";
        }
    }

    bool allGood = results.value("Cream Cheese").level == Level::Good &&
                   results.value("Sugar").level == Level::Good &&
                   results.value("Cream").level == Level::Good &&
                   results.value("Eggs").level == Level::Good;

    bool flavorComplete = results.contains("Vanilla Extract") &&
                          results.contains("Salt") &&
                          results.value("Vanilla Extract").level != Level::CriticalLow &&
                          results.value("Salt").level != Level::CriticalLow;

    if (!warnings.isEmpty()) {
        return "Your cheesecake will have some texture or flavor imbalance.";
    }

    if (allGood && flavorComplete) {
        return "Perfect cheesecake — structurally sound with balanced sweetness, richness, and full flavor depth.";
    }

    if (allGood) {
        return "Great cheesecake — structure is solid, but flavor could be enhanced with vanilla and salt.";
    }

    if (results.value("Eggs").level == Level::High) {
        return "Dense, rubbery cheesecake — still edible but not ideal texture.";
    }

    if (results.value("Cream").level == Level::High) {
        return "Very creamy but may struggle to set fully — chill it longer.";
    }

    return "Perfect cheesecake — great texture, set, and flavor balance!";
}
