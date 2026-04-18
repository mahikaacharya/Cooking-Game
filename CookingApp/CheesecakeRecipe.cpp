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

    m_baseIngredient = "Cream Cheese";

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
                                                  const QMap<QString, float>& ratios,
                                                  const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;

    float cheeseRaw = inputs.value("Cream Cheese", 0.0f);
    float sugarRaw  = inputs.value("Sugar",        0.0f);
    float creamRaw  = inputs.value("Cream",        0.0f);
    float eggsRaw   = inputs.value("Eggs",         0.0f);

    float sugar = ratios.value("Sugar", 0.0f);
    float cream = ratios.value("Cream", 0.0f);
    float eggs  = ratios.value("Eggs",  0.0f);

    int presentCount = 0;
    if (cheeseRaw > 0.1f) presentCount++;
    if (sugarRaw  > 0.1f) presentCount++;
    if (creamRaw  > 0.1f) presentCount++;
    if (eggsRaw   > 0.1f) presentCount++;

    if (presentCount == 0) {
        warnings << "The bowl is empty! Cheesecake requires cream cheese and eggs to form its characteristic custard structure.";
        return warnings;
    }

    if (presentCount == 1) {
        if (cheeseRaw > 0.1f) {
            warnings << "You have the cream cheese base, but it won't hold its shape when heated. You need eggs to act as the structural binder.";
        } else if (eggsRaw > 0.1f) {
            warnings << "You've added eggs, which provide protein, but without the fats from cream cheese, you'll just have an omelette!";
        } else if (sugarRaw > 0.1f) {
            warnings << "You've added sugar, but there's no fat or protein to sweeten. Add cream cheese and eggs to start the custard base.";
        } else if (creamRaw > 0.1f) {
            warnings << "Cream alone is just a liquid. It needs the density of cream cheese and the binding power of eggs to become a cake.";
        }
        return warnings;
    }

    if (cheeseRaw > 0 && eggsRaw <= 0)
        warnings << "No Eggs: Eggs provide the protein structure. Without them, the cake will never set.";
    if (cheeseRaw > 0 && sugarRaw <= 0)
        warnings << "No Sugar: Sugar interferes with protein bonding to keep the cake creamy rather than rubbery.";



    if (eggs < 20.0f && cream > 30.0f)
        warnings << "Structural Failure: Too much liquid fat (cream) and not enough binder (eggs). Result: Soup.";
    else if (eggs > 30.0f && cream < 20.0f)
        warnings << "Over-coagulation: Too many egg proteins with no dairy to soften them. Result: Rubbery texture.";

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
