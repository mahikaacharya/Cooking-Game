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

    addIngredient(Ingredient("Cream Cheese", "g", "1112",
                             {225.0f, 225.0f, 2000.0f, 2000.0f},
                             {
                                 {Level::CriticalLow,  "Under 225g: too small to realistically measure other ingredients. Critical failure."},
                                 {Level::Low,          "Small amount: everything else scales from cream cheese, small yield."},
                                 {Level::Good,         "Good base amount: everything else scales from here."},
                                 {Level::High,         "Large batch: getting close to the limit."},
                                 {Level::CriticalHigh, "Over 2000g: more than 10 blocks of cream cheese. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Sugar", "%", "333",
                             {15.0f, 25.0f, 35.0f, 40.0f},
                             {
                                 {Level::CriticalLow,  "0-15%: why make a cake with no sugar?"},
                                 {Level::Low,          "15-25%: eggs may set incorrectly, cake won't be light enough."},
                                 {Level::Good,         "25-35%: good flavor and proper protein interaction."},
                                 {Level::High,         "35-40%: very sweet but structure could still be intact."},
                                 {Level::CriticalHigh, "40%+: too loose, far too sweet. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Cream", "%", "278",
                             {0.0f, 20.0f, 30.0f, 40.0f},
                             {
                                 {Level::CriticalLow,  "No cream: very dense without it, possible without cream though."},
                                 {Level::Low,          "0-20%: not very creamy, can be dense."},
                                 {Level::Good,         "20-30%: good texture and density."},
                                 {Level::High,         "30-40%: very runny, starts having trouble setting."},
                                 {Level::CriticalHigh, "40%+: too soupy, doesn't set at all. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Eggs", "%", "278",
                             {16.0f, 20.0f, 30.0f, 40.0f},
                             {
                                 {Level::CriticalLow,  "0-16%: not enough protein to set. Critical failure."},
                                 {Level::Low,          "16-20%: may not set properly, not enough protein."},
                                 {Level::Good,         "20-30%: good texture and setting."},
                                 {Level::High,         "30-40%: rubbery but still edible."},
                                 {Level::CriticalHigh, "40%+: sweet quiche, not a cheesecake. Critical failure."}
                             }
                             ));
}

QStringList CheesecakeRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                                const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;

    float base = inputs.value("Cream Cheese", 0.0f);
    if (base <= 0) return {"Missing base ingredient: Cream Cheese."};

    float eggs         = inputs.value("Eggs", 0.0f);
    float sugar        = inputs.value("Sugar", 0.0f);
    float cream        = inputs.value("Cream", 0.0f);

    if (eggs < 20.0f && sugar < 25.0f)
        warnings << "Low eggs + low sugar: insufficient structure, cheesecake won't set.";
    if (eggs < 20.0f && sugar > 35.0f)
        warnings << "Low eggs + high sugar: sugar prevents protein coagulation, won't set.";
    if (eggs > 30.0f && sugar < 25.0f)
        warnings << "High eggs + low sugar: too much protein coagulation, rubbery texture.";
    if (eggs > 30.0f && sugar > 35.0f)
        warnings << "High eggs + high sugar: may set but too sugary and not creamy.";
    if (cream < 20.0f && eggs < 20.0f)
        warnings << "Low cream + low eggs: insufficient protein and fat, poor structure.";
    if (cream > 30.0f && eggs < 20.0f)
        warnings << "High cream + low eggs: too loose and watery, proteins can't coagulate.";
    if (cream < 20.0f && eggs > 30.0f)
        warnings << "Low cream + high eggs: rubbery and very dense.";
    if (cream > 30.0f && eggs > 30.0f)
        warnings << "High cream + high eggs: rubbery texture, too thin, flavor lost.";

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
