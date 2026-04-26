/**
 * @file SugarCookiesRecipe.cpp
 * @brief Simulates the scientific balance between fats, binders,
 * and starches to create the ideal sugar cookie texture.
 * AI was used in this section.
 *
 * @author Mahika Acharya
 * @version 04.19.2026
 */

#include "SugarCookiesRecipe.h"

QString scienceCookie = "A sugar cookie, or sugar biscuit, is a cookie with the main"
                        " ingredients being sugar, flour, butter, eggs, vanilla, and"
                        " either baking powder or baking soda. Sugar cookies may"
                        " be formed by hand, dropped, or rolled and cut into shapes."
                        " They may be decorated with additional sugar, icing, sprinkles,"
                        " or a combination of these. Decorative shapes and figures can be"
                        " cut into the rolled-out dough using a cookie cutter.\n\nFrom Wikipedia.";

// Constructs SugarcookiesRecipe
SugarCookiesRecipe::SugarCookiesRecipe() : Recipe("Sugar Cookies", scienceCookie)
{

    addIngredient(Ingredient("Flour", "g", "300",
                             {80.0f, 180.0f, 420.0f, 550.0f},
                             {
                                 {Level::CriticalLow,  "Under 80g: not enough starch to absorb the fat and sugar. The dough has no structural matrix and will not hold together."},
                                 {Level::Low,          "80-180g: small batch. Gluten development is limited but ratios still matter — keep other ingredients proportionally small."},
                                 {Level::Good,         "180-420g: ideal range for home baking. Enough starch to build structure while staying manageable."},
                                 {Level::High,         "420-550g: large batch. Make sure butter and eggs are scaled up or the dough will be very dry."},
                                 {Level::CriticalHigh, "Over 550g: the fat and liquid can no longer coat all the flour particles. Dough becomes unworkable and dry. Critical failure."}
                             }));

    addIngredient(Ingredient("Sugar", "g", "200",
                             {50.0f, 130.0f, 250.0f, 310.0f},
                             {
                                 {Level::CriticalLow,  "Under 50g: virtually no sugar means no browning via the Maillard reaction and no spread. The cookie will be pale and tasteless."},
                                 {Level::Low,          "50-130g: below ideal sweetness. Cookies will spread too much and have poor color since there is not enough sugar to caramelize."},
                                 {Level::Good,         "130-250g: ideal sweetness range. Sugar dissolves into butter creating tiny air pockets during creaming, giving lift and spread."},
                                 {Level::High,         "250-310g: excess sugar resists dissolving fully, creating a gritty texture. Cookies spread very thin and become fragile when cool."},
                                 {Level::CriticalHigh, "Over 310g: undissolved sugar crystals make the dough grainy and structurally weak. The cookie falls apart. Critical failure."}
                             }));

    addIngredient(Ingredient("Butter", "g", "170",
                             {50.0f, 110.0f, 210.0f, 260.0f},
                             {
                                 {Level::CriticalLow,  "Under 50g: almost no fat means gluten develops freely and fully, producing a tough, hard, cracker-like result with no tenderness."},
                                 {Level::Low,          "50-110g: insufficient fat to properly coat gluten strands. The cookie is dry, crumbly, and lacks the characteristic tender bite."},
                                 {Level::Good,         "110-210g: ideal fat range. Butter coats flour particles and inhibits gluten formation, creating the tender, melt-in-your-mouth texture."},
                                 {Level::High,         "210-260g: too much fat causes excessive spread during baking. The cookie flattens into a greasy thin disc with poor structure."},
                                 {Level::CriticalHigh, "Over 260g: fat completely overwhelms the dry ingredients. The dough cannot hold any shape and bakes into a greasy puddle. Critical failure."}
                             }));

    addIngredient(Ingredient("Eggs", "g", "50",
                             {10.0f, 30.0f, 70.0f, 95.0f},
                             {
                                 {Level::CriticalLow,  "Under 10g: no binding protein means the dough crumbles into sand. The fat and sugar have nothing to hold them together."},
                                 {Level::Low,          "10-30g: insufficient egg protein for binding. Cookies are very fragile and fall apart easily after baking."},
                                 {Level::Good,         "30-70g: ideal protein and moisture contribution. Egg proteins set during baking and lock the structure of the cookie in place."},
                                 {Level::High,         "70-95g: excess egg protein causes over-setting. The cookie becomes dense, spongy, and cakey rather than crisp or chewy."},
                                 {Level::CriticalHigh, "Over 95g: the dough becomes a wet batter. When baked it sets like scrambled egg rather than a cookie. Critical failure."}
                             }));

    addIngredient(Ingredient("Vanilla Extract", "g", "5",
                             {0.1f, 2.0f, 9.0f, 13.0f},
                             {
                                 {Level::CriticalLow,  "No vanilla: cookies taste flat and one-dimensional. Vanilla's aromatic compounds mask off-flavors and round out the sweetness."},
                                 {Level::Low,          "Under 2g: barely detectable aroma. The flavor gap is noticeable when compared to a properly flavored cookie."},
                                 {Level::Good,         "2-9g: ideal aromatic range. Vanilla compounds complement the butter-sugar interaction and add warmth to the flavor profile."},
                                 {Level::High,         "9-13g: strong vanilla presence. Still pleasant but the alcohol in the extract becomes slightly noticeable on the palate."},
                                 {Level::CriticalHigh, "Over 13g: the ethanol in vanilla extract creates a bitter, soapy, medicinal aftertaste that dominates the cookie. Critical failure."}
                             }));

    addIngredient(Ingredient("Salt", "g", "4",
                             {0.1f, 2.0f, 7.0f, 11.0f},
                             {
                                 {Level::CriticalLow,  "No salt: without sodium ions to suppress bitterness and enhance sweetness perception, the cookie tastes cloying and one-note."},
                                 {Level::Low,          "Under 2g: slightly flat flavor. Salt's role in suppressing bitterness and enhancing sweetness is underperformed."},
                                 {Level::Good,         "2-7g: ideal salt range. Sodium ions interact with taste receptors to suppress bitterness, amplify sweetness, and create flavor complexity."},
                                 {Level::High,         "7-11g: the salt flavor becomes distinctly noticeable in a sweet context. The sweetness-salt balance tips the wrong way."},
                                 {Level::CriticalHigh, "Over 11g: inedible saltiness completely overwhelms every other flavor. Critical failure."}
                             }));
}

// Analyzes interactions like tenderizing effect of fat vs protein binding
QStringList SugarCookiesRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                                    const QMap<QString, float>& ratios,
                                                    const QMap<QString, IngredientResult>& results) const
{

    QStringList warnings;

    float flourRaw   = inputs.value("Flour",           0.0f);
    float sugarRaw   = inputs.value("Sugar",           0.0f);
    float butterRaw  = inputs.value("Butter",          0.0f);
    float eggsRaw    = inputs.value("Eggs",            0.0f);
    float vanillaRaw = inputs.value("Vanilla Extract", 0.0f);
    float saltRaw    = inputs.value("Salt",            0.0f);

    float flour   = ratios.value("Flour",           0.0f);
    float sugar   = ratios.value("Sugar",           0.0f);
    float butter  = ratios.value("Butter",          0.0f);
    float eggs    = ratios.value("Eggs",            0.0f);
    float salt    = ratios.value("Salt",            0.0f);

    int presentCount = 0;
    if (flourRaw   > 0.1f) {
        presentCount++;
    }
    if (butterRaw  > 0.1f) {
        presentCount++;
    }
    if (sugarRaw   > 0.1f) {
        presentCount++;
    }
    if (eggsRaw    > 0.1f) {
        presentCount++;
    }
    if (vanillaRaw > 0.1f) {
        presentCount++;
    }
    if (saltRaw    > 0.1f) {
        presentCount++;
    }

    if (presentCount == 0) {
        warnings << "The bowl is empty! Cookies require flour, fat, and sugar to form a dough.";
        return warnings;
    }

    if (presentCount == 1) {
        if (flourRaw > 0.1f) {
            warnings << "You have flour for structure, but no fat to tenderize it. You need butter!";
        } else if (vanillaRaw > 0.1f) {
            warnings << "Vanilla extract is a powerful aromatic, but it needs a dough base to carry the flavor.";
        } else if (saltRaw > 0.1f) {
            warnings << "Salt enhances flavor, but salt alone isn't a cookie! Add your flour and butter.";
        } else if (butterRaw > 0.1f) {
            warnings << "You've added butter, but without flour it will just melt. Add dry ingredients!";
        } else if (sugarRaw > 0.1f) {
            warnings << "Sugar provides sweetness and browning, but needs a dough structure to hold it.";
        } else if (eggsRaw > 0.1f) {
            warnings << "Eggs are a binder with nothing to bind! Add flour and fat.";
        }
        return warnings;
    }

    // Missing ingredient warnings
    if (flourRaw <= 0.1f) {
        warnings << "No flour: flour is the structural anchor of a cookie. Without gluten there is no dough.";
        return warnings;
    }
    if (butterRaw <= 0.1f) {
        warnings << "No butter: fat coats gluten strands and keeps cookies tender. Without it the result is rock-hard.";
    }
    if (eggsRaw <= 0.1f) {
        warnings << "No eggs: eggs provide the binding proteins that hold the dough together. Cookies will crumble.";
    }
    if (sugarRaw <= 0.1f) {
        warnings << "No sugar: sugar does more than sweeten — it controls spread and gives cookies their golden color.";
    }
    if (vanillaRaw <= 0.1f) {
        warnings << "No vanilla: the cookies will taste flat and one-dimensional without this key aromatic.";
    }
    if (saltRaw <= 0.1f) {
        warnings << "No salt: salt balances sweetness and enhances all other flavors. These will taste cloying.";
    }

    // Butter + Eggs (gram thresholds)
    if (butterRaw > 0.1f && eggsRaw > 0.1f) {
        if (butter > 185.0f && eggs > 65.0f) {
            warnings << "High butter + high eggs: too much fat and liquid together. Dough spreads into a flat greasy puddle.";
        } else if (butter > 185.0f && eggs < 25.0f) {
            warnings << "High butter + low eggs: butter can't bind without enough eggs. Cookies spread and fall apart.";
        } else if (butter < 80.0f && eggs > 65.0f) {
            warnings << "Low butter + high eggs: protein-heavy dough with not enough fat. Cookies will be rubbery and tough.";
        } else if (butter < 80.0f && eggs < 25.0f) {
            warnings << "Low butter + low eggs: very dry, crumbly dough. Lacks both fat and binding structure.";
        }
    }

    // Sugar + Butter
    if (sugarRaw > 0.1f && butterRaw > 0.1f) {
        if (sugar > 220.0f && butter > 185.0f) {
            warnings << "High sugar + high butter: cookies will be very greasy and sweet, spreading into thin crispy discs.";
        } else if (sugar > 220.0f && butter < 80.0f) {
            warnings << "High sugar + low butter: not enough fat to dissolve the sugar. Cookies will be gritty and crumbly.";
        } else if (sugar < 100.0f && butter > 185.0f) {
            warnings << "Low sugar + high butter: too much fat with not enough sugar for structure. Cookies melt flat.";
        } else if (sugar < 100.0f && butter < 80.0f) {
            warnings << "Low sugar + low butter: very dry, bland dough with almost no flavor or tenderness.";
        }
    }

    // Sugar + Eggs
    if (sugarRaw > 0.1f && eggsRaw > 0.1f) {
        if (sugar > 220.0f && eggs > 65.0f) {
            warnings << "High sugar + high eggs: cookies will be dense, cakey, and very sweet.";
        } else if (sugar < 100.0f && eggs < 25.0f) {
            warnings << "Low sugar + low eggs: pale, fragile cookies with no structure or flavor.";
        }
    }

    // Flour interactions
    if (flourRaw > 0.1f) {
        if (flour > 1200.0f && butter < 80.0f && eggs < 25.0f) {
            warnings << "Way too much flour + low butter + low eggs: extremely dry and unworkable dough.";
        } else if (flour > 1200.0f && butter < 80.0f) {
            warnings << "Too much flour + low butter: fat can't coat all the flour particles. Very dry dough.";
        }
    }

    // Salt + Sugar
    if (saltRaw > 0.1f && sugarRaw > 0.1f && salt > 6.0f && sugar < 100.0f) {
        warnings << "High salt + low sugar: salt overwhelms the weak sweetness. Cookies will taste savory and off.";
    }

    // Three-way
    if (butter > 185.0f && eggs > 65.0f && sugar < 100.0f) {
        warnings << "High butter + high eggs + low sugar: nothing to hold the fat and liquid together. Total structural failure.";
    } else if (butter < 80.0f && eggs < 25.0f && sugar < 100.0f) {
        warnings << "Low butter + low eggs + low sugar: all three key components are too low. This won't form a dough.";
    }

    return warnings;
}

QString SugarCookiesRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                          const QStringList& warnings) const
{
    for (auto it = results.begin(); it != results.end(); ++it) {
        if (it.value().isCritical()) {
            return "Critical failure — your cookies couldn't come together properly.";
        }
    }

    QStringList goodThings;
    QStringList badThings;

    if (results.value("Flour").level  == Level::Good) {
        goodThings << "flour amount";
    }
    if (results.value("Butter").level == Level::Good) {
        goodThings << "butter ratio";
    }
    if (results.value("Sugar").level  == Level::Good) {
        goodThings << "sugar level";
    }
    if (results.value("Eggs").level   == Level::Good) {
        goodThings << "egg quantity";
    }
    if (results.value("Salt").level   == Level::Good) {
        goodThings << "salt balance";
    }
    if (results.value("Vanilla Extract").level == Level::Good) {
        goodThings << "vanilla flavor";
    }

    if (results.value("Butter").level == Level::High) {
        badThings << "butter is a little high — cookies may spread";
    }
    if (results.value("Butter").level == Level::Low) {
        badThings << "butter is a little low — cookies may be dry";
    }
    if (results.value("Sugar").level  == Level::High) {
        badThings << "sugar is a little high — cookies will be very sweet";
    }
    if (results.value("Sugar").level  == Level::Low) {
        badThings << "sugar is a little low — cookies may be pale and bland";
    }
    if (results.value("Eggs").level   == Level::High) {
        badThings << "eggs are a little high — expect a cakey texture";
    }
    if (results.value("Eggs").level   == Level::Low) {
        badThings << "eggs are a little low — cookies may crumble";
    }
    if (results.value("Salt").level   == Level::Low) {
        badThings << "could use a touch more salt for flavor depth";
    }
    if (results.value("Vanilla Extract").level == Level::Low) {
        badThings << "vanilla is on the light side";
    }

    if (!warnings.isEmpty() && goodThings.isEmpty()) {
        return "Needs work — check the science notes for what to fix.";
    }

    if (goodThings.size() >= 4 && badThings.isEmpty()) {
        return "Great ratios — you should get a well-structured, flavorful sugar cookie!";
    }

    if (!goodThings.isEmpty() && !badThings.isEmpty()) {
        return "Solid cookie — your " + goodThings.join(", ") +
               " are spot on, but " + badThings.join(" and ") + ".";
    }

    if (!goodThings.isEmpty()) {
        return "Good effort! Your " + goodThings.join(", ") + " are well measured.";
    }

    return "Cookie will be edible but needs adjustment — check the breakdown above.";
}
