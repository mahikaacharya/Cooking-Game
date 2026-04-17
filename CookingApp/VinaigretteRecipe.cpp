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

VinaigretteRecipe::VinaigretteRecipe() : Recipe("Vinaigrette", scienceVinaigrette) {

    addIngredient(Ingredient("Vinegar", "g", "230",
                             {10.0f, 10.0f, 450.0f, 450.0f},
                             {
                                 {Level::CriticalLow,  "Under 10g: too little to measure accurately. Critical failure."},
                                 {Level::Low,          "Small amount: everything else is based on this, small yield."},
                                 {Level::Good,         "Good base amount: everything else scales from here."},
                                 {Level::High,         "Large batch: dressing will go bad before being eaten."},
                                 {Level::CriticalHigh, "Over 450g: too large a batch, will spoil. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Oil", "%", "690",
                             {100.0f, 200.0f, 400.0f, 450.0f},
                             {
                                 {Level::CriticalLow,  "0-100%: just flavored vinegar, not a dressing."},
                                 {Level::Low,          "100-200%: doesn't coat food, too acidic and harsh."},
                                 {Level::Good,         "200-400%: best ratio, coats food well."},
                                 {Level::High,         "400-450%: thick and creamy, very little acidity."},
                                 {Level::CriticalHigh, "450%+: just lightly flavored oil. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Salt", "%", "3",
                             {0.0f, 1.0f, 2.0f, 5.0f},
                             {
                                 {Level::CriticalLow,  "No salt: flat, underdeveloped flavor."},
                                 {Level::Low,          "0-1%: slightly less flavorful but acceptable."},
                                 {Level::Good,         "1-2%: good flavor balance."},
                                 {Level::High,         "2-5%: metallic and gross."},
                                 {Level::CriticalHigh, "5%+: inedible. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Mustard", "%", "107",
                             {18.0f, 18.0f, 75.0f, 75.0f},
                             {
                                 {Level::CriticalLow,  "0-18%: oil and vinegar separate in minutes, poor emulsification."},
                                 {Level::Low,          "0-18%: weak emulsifier, dressing separates quickly."},
                                 {Level::Good,         "18-75%: good emulsification, ratio depends on desired flavor."},
                                 {Level::High,         "18-75%: strong emulsifier, stable dressing."},
                                 {Level::CriticalHigh, "75%+: too much mustard, just oily mustard at this point."}
                             }
                             ));
}

QStringList VinaigretteRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                                   const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;

    float vinegar = inputs.value("Vinegar", 0.0f);
    if (vinegar <= 0) return {"Missing base ingredient: Vinegar."};

    float oil     = inputs.value("Oil", 0.0f);
    float mustard = inputs.value("Mustard", 0.0f);

    if (oil > 400.0f && mustard < 18.0f)
        warnings << "High oil + low mustard: dressing will separate almost immediately.";
    if (oil < 200.0f && mustard > 75.0f)
        warnings << "Low oil + high mustard: overwhelmingly mustardy with barely any dressing.";
    if (mustard < 18.0f)
        warnings << "Without enough mustard the mixture separates too easily — constant agitation required.";

    return warnings;
}

QString VinaigretteRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                         const QStringList& warnings) const {
    for (auto it = results.begin(); it != results.end(); ++it)
        if (it.value().isCritical())
            return "Critical failure — your vinaigrette won't hold together.";

    if (!warnings.isEmpty())
        return "Your vinaigrette will have emulsification or flavor issues.";

    if (results.value("Oil").level == Level::High)
        return "Thick, creamy dressing — great for dipping or heavier salads.";
    if (results.value("Oil").level == Level::Low)
        return "Light, acidic dressing — sharp flavor, good for delicate greens.";

    return "Well-balanced vinaigrette — good emulsification and flavor!";
}
