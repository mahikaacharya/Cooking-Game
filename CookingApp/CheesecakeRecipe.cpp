/**
 * @file CheesecakeRecipe.cpp
 * @brief Handles the culinary science of cheesecake, evaluating the
 * balance between dairy fats, protein binders, and structural sweeteners.
 * AI was used in this section.
 *
 * @author Mahika Acharya
 * @version 04.19.2026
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
                             {200.0f, 350.0f, 800.0f, 1100.0f},
                             {
                                 {Level::CriticalLow,  "Under 200g: not enough cream cheese to form a meaningful base. Other ingredients cannot be measured accurately at this scale."},
                                 {Level::Low,          "200-350g: small batch. Protein coagulation is possible but yield is limited — keep all other ingredients proportionally small."},
                                 {Level::Good,         "350-800g: ideal range. Cream cheese provides the fat and casein proteins that form the structural matrix of the cheesecake."},
                                 {Level::High,         "800-1100g: large batch. Ensure eggs are scaled up sufficiently — this much cream cheese needs more protein to set properly."},
                                 {Level::CriticalHigh, "Over 1100g: exceeds typical home baking capacity. The sheer fat content overwhelms the eggs' ability to coagulate the mixture. Critical failure."}
                             }));

    addIngredient(Ingredient("Sugar", "g", "150",
                             {30.0f, 80.0f, 220.0f, 280.0f},
                             {
                                 {Level::CriticalLow,  "Under 30g: virtually no sugar means the cheesecake will taste sour and sharp from the lactic acid in the cream cheese."},
                                 {Level::Low,          "30-80g: insufficient sugar. The cream cheese flavor dominates unpleasantly and the egg proteins may set too tightly without sugar to moderate them."},
                                 {Level::Good,         "80-220g: ideal sugar range. Sugar moderates protein coagulation by competing with egg proteins for water, producing a creamier, softer set."},
                                 {Level::High,         "220-280g: excess sugar absorbs too much water from the eggs. This weakens protein coagulation and produces an overly sweet, soft result."},
                                 {Level::CriticalHigh, "Over 280g: sugar concentration is so high it severely disrupts protein coagulation. The cheesecake will not set properly. Critical failure."}
                             }));

    addIngredient(Ingredient("Cream", "g", "125",
                             {20.0f, 70.0f, 200.0f, 260.0f},
                             {
                                 {Level::CriticalLow,  "Under 20g: without cream the cheesecake has very little free fat to lubricate the protein network. The result is dense and grainy."},
                                 {Level::Low,          "20-70g: insufficient cream. The texture will be noticeably dense and the mouthfeel will feel heavy rather than silky."},
                                 {Level::Good,         "70-200g: ideal cream range. The fat globules in cream interrupt the protein network just enough to give a smooth, creamy texture."},
                                 {Level::High,         "200-260g: too much cream adds excess liquid. The egg proteins are diluted and the cheesecake struggles to set without extended chilling."},
                                 {Level::CriticalHigh, "Over 260g: cream completely overwhelms the egg proteins. The cheesecake cannot set regardless of baking time. Critical failure."}
                             }));

    addIngredient(Ingredient("Eggs", "g", "125",
                             {30.0f, 70.0f, 180.0f, 230.0f},
                             {
                                 {Level::CriticalLow,  "Under 30g: not enough egg protein to coagulate the mixture. The cheesecake stays liquid in the center no matter how long it bakes."},
                                 {Level::Low,          "30-70g: insufficient protein. The cheesecake may partially set but will be very soft and jiggly even after full chilling time."},
                                 {Level::Good,         "70-180g: ideal egg range. Egg proteins denature and coagulate during baking, forming the gel network that gives cheesecake its sliceable texture."},
                                 {Level::High,         "180-230g: excess protein over-coagulates. The gel network becomes too tight, producing a dense, rubbery texture similar to a baked custard."},
                                 {Level::CriticalHigh, "Over 230g: extreme protein coagulation produces a texture more like scrambled egg than cheesecake. Critical failure."}
                             }));

    addIngredient(Ingredient("Salt", "g", "2",
                             {0.1f, 1.0f, 5.0f, 7.0f},
                             {
                                 {Level::CriticalLow,  "No salt: without salt the sweetness feels flat and the lactic acid tang of the cream cheese is more noticeable and unpleasant."},
                                 {Level::Low,          "Under 1g: slightly underseasoned. The cheesecake's flavor lacks depth and the sweetness feels one-dimensional."},
                                 {Level::Good,         "1-5g: ideal salt range. Sodium ions enhance sweetness perception and suppress the sour notes from the cream cheese's lactic acid."},
                                 {Level::High,         "5-7g: noticeably salty for a dessert. The salt competes with the sweetness and makes the cheesecake taste savory."},
                                 {Level::CriticalHigh, "Over 7g: inedibly salty. Completely ruins the dessert flavor profile. Critical failure."}
                             }));

    addIngredient(Ingredient("Vanilla Extract", "g", "5",
                             {0.1f, 2.0f, 10.0f, 14.0f},
                             {
                                 {Level::CriticalLow,  "No vanilla: cheesecake tastes flat and one-dimensional. Vanilla's aromatic compounds mask the eggy notes and round out the dairy richness."},
                                 {Level::Low,          "Under 2g: barely detectable. The flavor gap is noticeable — the dairy and egg flavors aren't rounded out by vanilla's aromatic complexity."},
                                 {Level::Good,         "2-10g: ideal aromatic range. Vanilla compounds complement the fat-sugar interaction and add warmth that balances the tanginess of cream cheese."},
                                 {Level::High,         "10-14g: strong vanilla presence. Still pleasant but the ethanol in the extract starts to create a slight medicinal edge."},
                                 {Level::CriticalHigh, "Over 14g: the ethanol in vanilla extract creates a bitter, soapy, overpowering aftertaste. Critical failure."}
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

    QStringList goodThings;
    QStringList badThings;

    if (results.value("Cream Cheese").level == Level::Good) {
        goodThings << "cream cheese base";
    }
    if (results.value("Sugar").level == Level::Good) {
        goodThings << "sugar level";
    }
    if (results.value("Cream").level == Level::Good) {
        goodThings << "cream amount";
    }
    if (results.value("Eggs").level == Level::Good) {
        goodThings << "egg quantity";
    }
    if (results.value("Salt").level == Level::Good) {
        goodThings << "salt balance";
    }
    if (results.value("Vanilla Extract").level == Level::Good) {
        goodThings << "vanilla flavor";
    }

    if (results.value("Eggs").level == Level::High) {
        badThings << "eggs are high — expect a rubbery, dense texture";
    }
    if (results.value("Eggs").level == Level::Low) {
        badThings << "eggs are low — cheesecake may not set properly";
    }
    if (results.value("Cream").level == Level::High) {
        badThings << "cream is high — batter is very loose and may struggle to set";
    }
    if (results.value("Cream").level == Level::Low) {
        badThings << "cream is low — cheesecake will be very dense and heavy";
    }
    if (results.value("Sugar").level == Level::High) {
        badThings << "sugar is high — very sweet and may affect protein setting";
    }
    if (results.value("Sugar").level == Level::Low) {
        badThings << "sugar is low — cheesecake will taste sour and proteins may set incorrectly";
    }
    if (results.value("Salt").level == Level::Low) {
        badThings << "could use more salt to balance the sweetness";
    }
    if (results.value("Vanilla Extract").level == Level::Low) {
        badThings << "vanilla is on the light side — flavor will be one-dimensional";
    }

    if (!warnings.isEmpty() && goodThings.isEmpty()) {
        return "Needs work — check the science notes for what to fix.";
    }

    if (results.value("Eggs").level == Level::High && goodThings.size() >= 3) {
        return "Dense, rubbery cheesecake — still edible but not the ideal creamy texture.";
    }
    if (results.value("Cream").level == Level::High && goodThings.size() >= 3) {
        return "Very creamy but may struggle to set — chill it longer than usual.";
    }

    if (goodThings.size() >= 5 && badThings.isEmpty()) {
        return "Perfect cheesecake — structurally sound with balanced sweetness, richness, and full flavor depth.";
    }

    if (!goodThings.isEmpty() && !badThings.isEmpty()) {
        return "Solid cheesecake — your " + goodThings.join(", ") +
               " are spot on, but " + badThings.join(" and ") + ".";
    }

    if (!goodThings.isEmpty()) {
        return "Good effort! Your " + goodThings.join(", ") + " are well measured.";
    }

    return "Cheesecake needs adjustment — check the breakdown above.";
}
