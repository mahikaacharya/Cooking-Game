/**
 * @file VinaigretteRecipe.cpp
 * @brief Simulates the scientific process of combining immiscible liquids.
 * It evaluates the role of surfactants and seasoning balance in creating a
 * stable, well-rounded dressing.
 * AI was used in this section.
 *
 * @author Mahika Acharya
 * @version 04.19.2026
 */

#include "VinaigretteRecipe.h"

QString scienceVinaigrette = "Vinaigrette is a dressing made by mixing an edible oil with a mild"
                             " acid such as vinegar (acetic acid) or lemon juice (citric acid)."
                             " The mixture can be enhanced with salt, herbs and/or spices. It is"
                             " used most commonly as a salad dressing, but can also be used as"
                             " a marinade.\n\nTraditionally, a vinaigrette consists of 3 parts oil"
                             " and 1 part vinegar mixed into a stable emulsion, but the term is also"
                             " applied to mixtures with different proportions and to unstable emulsions"
                             " which last only a short time before separating into layered oil and"
                             " vinegar phases.\n\nFrom Wikipedia.";

// Constructs VinaigretteRecipe
VinaigretteRecipe::VinaigretteRecipe() : Recipe("Vinaigrette", scienceVinaigrette)
{

    addIngredient(Ingredient("Vinegar", "g", "60",
                             {10.0f, 10.0f, 450.0f, 450.0f},
                             {
                                 {Level::CriticalLow,  "Under 10g: too little to base a dressing on."},
                                 {Level::Low,          "Small batch."},
                                 {Level::Good,         "10-450g: good base amount."},
                                 {Level::High,         "Large batch."},
                                 {Level::CriticalHigh, "Over 450g: too large, will spoil. Critical failure."}
                             }));

    addIngredient(Ingredient("Oil", "g", "180",
                             {0.1f, 60.0f, 240.0f, 270.0f},
                             {
                                 {Level::CriticalLow,  "No oil: just flavored vinegar, not a dressing."},
                                 {Level::Low,          "Under 60g: doesn't coat food, too acidic."},
                                 {Level::Good,         "60-240g: best ratio, coats food well."},
                                 {Level::High,         "240-270g: thick and creamy, little acidity."},
                                 {Level::CriticalHigh, "Over 270g: just lightly flavored oil. Critical failure."}
                             }));

    addIngredient(Ingredient("Salt", "g", "2",
                             {0.1f, 0.1f, 4.0f, 10.0f},
                             {
                                 {Level::CriticalLow,  "No salt: flat, underdeveloped flavor."},
                                 {Level::Low,          "Small amount: slightly less flavorful."},
                                 {Level::Good,         "Good flavor balance."},
                                 {Level::High,         "Too much: metallic and gross."},
                                 {Level::CriticalHigh, "Over 10g: inedible. Critical failure."}
                             }));

    addIngredient(Ingredient("Mustard", "g", "18",
                             {0.1f, 10.0f, 45.0f, 45.0f},
                             {
                                 {Level::CriticalLow,  "No mustard: oil and vinegar separate immediately."},
                                 {Level::Low,          "Under 10g: weak emulsifier, dressing separates quickly."},
                                 {Level::Good,         "10-45g: good emulsification."},
                                 {Level::High,         "Strong emulsifier, stable dressing."},
                                 {Level::CriticalHigh, "Over 45g: too much mustard. Critical failure."}
                             }));
}

// Analyzes physical stability of mixture
QStringList VinaigretteRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                                   const QMap<QString, float>& ratios,
                                                   const QMap<QString, IngredientResult>& results) const
{
    QStringList warnings;

    float vinegarRaw = inputs.value("Vinegar", 0.0f);
    float oilRaw     = inputs.value("Oil",     0.0f);
    float mustardRaw = inputs.value("Mustard", 0.0f);
    float saltRaw    = inputs.value("Salt",    0.0f);

    float oil     = ratios.value("Oil",     0.0f);
    float mustard = ratios.value("Mustard", 0.0f);
    float salt    = ratios.value("Salt",    0.0f);


    int presentCount = 0;
    if (vinegarRaw > 0.1f) {
        presentCount++;
    }
    if (oilRaw     > 0.1f) {
        presentCount++;
    }
    if (mustardRaw > 0.1f) {
        presentCount++;
    }
    if (saltRaw    > 0.1f) {
        presentCount++;
    }

    if (presentCount == 0) {
        warnings << "The bowl is empty! An emulsion requires oil and an acid like vinegar.";
        return warnings;
    }

    if (presentCount == 1) {
        if (mustardRaw > 0.1f) {
            warnings << "You've added mustard, which is a great emulsifier, but it has nothing to bond! "
                        "Add oil and vinegar to see how the mustard bridges the two.";
        } else if (vinegarRaw > 0.1f) {
            warnings << "Vinegar alone is just an acid. To create a dressing, you need a fat (oil) to balance the pH.";
        } else if (oilRaw > 0.1f) {
            warnings << "Oil alone is just fat. You need an acidic reactant like vinegar to create the brightness of a vinaigrette.";
        } else {
            warnings << "You've added salt, but salt alone isn't a dressing. It needs a liquid base to dissolve into!";
        }
        return warnings;
    }

    // Missing ingredient warnings
    if (vinegarRaw > 0.1f && oilRaw <= 0.1f) {
        warnings << "No oil: vinegar alone is just acid. Oil is essential for a vinaigrette.";
    } else if (oilRaw > 0.1f && vinegarRaw <= 0.1f) {
        warnings << "No vinegar: oil alone is not a dressing. Acid is what makes a vinaigrette.";
    }

    if (mustardRaw <= 0.1f) {
        warnings << "No mustard: without an emulsifier the oil and vinegar will separate almost immediately.";
    }
    if (saltRaw <= 0.1f) {
        warnings << "No salt: the dressing will taste flat and underdeveloped.";
    }

    // Oil ratio
    if (oilRaw <= 0.1f) {
        // - some code -
    } else if (oil > 270.0f) {
        warnings << "Critical oil: completely overwhelms the vinegar. Just lightly flavored oil, not a dressing.";
    } else if (oil > 240.0f && mustardRaw > 0.1f && mustard < 10.0f) {
        warnings << "Very high oil + low mustard: emulsifier is overwhelmed. Dressing separates in seconds.";
    } else if (oil > 240.0f) {
        warnings << "High oil ratio: dressing is thick but the vinegar flavor is nearly gone.";
    } else if (oil < 60.0f && mustardRaw > 0.1f && mustard > 45.0f) {
        warnings << "Low oil + high mustard: overpowering mustard with barely any dressing base.";
    } else if (oil < 60.0f) {
        warnings << "Oil ratio too low: dressing is too acidic and harsh, won't coat food properly.";
    } else if (mustardRaw > 0.1f && mustard < 10.0f) {
        warnings << "Insufficient mustard: dressing requires constant agitation to stay mixed.";
    }

    // Salt interactions
    if (saltRaw <= 0.1f) {
        // - some code -
    } else if (salt > 10.0f) {
        warnings << "Critical salt: completely inedible regardless of other ratios.";
    } else if (salt > 4.0f && mustardRaw > 0.1f && mustard > 45.0f) {
        warnings << "High salt + high mustard: extremely pungent and salty. Oily mustard paste, not a dressing.";
    } else if (salt > 4.0f) {
        warnings << "High salt: both salt and vinegar are sharp flavors. Dressing will taste harsh and metallic.";
    }

    // Mustard
    if (mustardRaw > 0.1f && mustard > 45.0f && saltRaw > 0.1f && salt < 1.0f) {
        warnings << "High mustard + low salt: mustard flavor is overwhelming without salt to balance it.";
    }

    // Positive confirmation
    if (oilRaw > 0.1f && mustardRaw > 0.1f && saltRaw > 0.1f && oil >= 60.0f && oil <= 240.0f && mustard >= 10.0f && mustard <= 45.0f && salt >= 0.5f && salt <= 4.0f) {
        warnings << "Good oil, mustard, and salt balance: this vinaigrette should emulsify and taste well-rounded.";
    }

    return warnings;
}

// Determines final quality of vinaigrette
QString VinaigretteRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                         const QStringList& warnings) const
{
    for (auto it = results.begin(); it != results.end(); ++it) {
        if (it.value().isCritical()) {
            return "Critical failure — your vinaigrette won't hold together.";
        }
    }

    QStringList goodThings;
    QStringList badThings;

    if (results.value("Vinegar").level == Level::Good) {
        goodThings << "vinegar base";
    }
    if (results.value("Oil").level == Level::Good) {
        goodThings << "oil ratio";
    }
    if (results.value("Mustard").level == Level::Good) {
        goodThings << "emulsifier amount";
    }
    if (results.value("Salt").level == Level::Good) {
        goodThings << "salt balance";
    }

    if (results.value("Oil").level == Level::High) {
        badThings << "oil is high — dressing will be thick with very little acidity";
    }
    if (results.value("Oil").level == Level::Low) {
        badThings << "oil is low — dressing is too acidic and won't coat food properly";
    }
    if (results.value("Mustard").level == Level::High) {
        badThings << "mustard is high — flavor will be overwhelming and pungent";
    }
    if (results.value("Mustard").level == Level::Low) {
        badThings << "mustard is low — oil and vinegar will separate quickly";
    }
    if (results.value("Salt").level == Level::High) {
        badThings << "salt is high — dressing will taste harsh and metallic";
    }
    if (results.value("Salt").level == Level::Low) {
        badThings << "salt is low — flavor will feel flat and underdeveloped";
    }

    if (!warnings.isEmpty() && goodThings.isEmpty()) {
        return "Needs work — check the science notes for what to fix.";
    }

    if (results.value("Oil").level == Level::High && goodThings.size() >= 2) {
        return "Thick creamy dressing — great for dipping or heavier salads, but low on acidity.";
    }
    if (results.value("Oil").level == Level::Low && goodThings.size() >= 2) {
        return "Light acidic dressing — sharp and bright, good for delicate greens.";
    }

    if (goodThings.size() >= 3 && badThings.isEmpty()) {
        return "Well-balanced vinaigrette — great emulsification and flavor!";
    }

    if (!goodThings.isEmpty() && !badThings.isEmpty()) {
        return "Solid dressing — your " + goodThings.join(", ") +
               " are right, but " + badThings.join(" and ") + ".";
    }

    if (!goodThings.isEmpty()) {
        return "Good effort! Your " + goodThings.join(", ") + " are well measured.";
    }

    return "Vinaigrette needs adjustment — check the breakdown above.";
}
