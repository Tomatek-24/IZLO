#include <stddef.h>
#include "cnf.h"

//
// LOGIN: xdrapet00
//

/** Funkce demonstrující vytvoření nové (arbitrárně vybrané) klauzule
 * ve tvaru "h_{0,1} || -v_{0,1}" do výrokové formule
 * @param formula výroková formule, do níž bude klauzule přidána
 */
void conditions_example(CNF *formula)
{
    assert(formula != NULL);

    // vytvoření nové klauzule
    Clause *cl = create_new_clause(formula);

    // přidání proměnné h_{0,1} do klauzule
    // proměnná říká, že v regionu 0 je produkován produkt 1 jako hlavní
    // cl - klauzule, do níž přidáváme literál
    // true - značí, že přidaný literál je pozitivní proměnná
    // MAIN_PRODUCT - značí, že pracujeme s hlavním produktem
    // 0 - značí region s indexem 0
    // 1 - značí produkt s indexem 1
    add_literal_to_clause(cl, true, MAIN_PRODUCT, 0, 1);

    // přidání proměnné -v_{0,1} do klauzule
    // proměnná říká, že v regionu 0 není produkován produkt 1 jako vedlejší
    // cl - klauzule, do níž přidáváme literál
    // false - značí, že přidaný literál je negativní proměnná
    // SIDE_PRODUCT - značí, že pracujeme s vedlejším produktem
    // 0 - značí region s indexem 0
    // 1 - značí produkt s indexem 1
    add_literal_to_clause(cl, false, SIDE_PRODUCT, 0, 1);
}

/** Funkce vytvářející klauzule ošetřující podmínku, že v každém regionu
 * je produkován alespoň jeden hlavní produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void all_regions_min_one_main_product(CNF *formula, unsigned num_of_regions, unsigned num_of_products)
{
    assert(formula != NULL);
    assert(num_of_regions > 0);

    for (unsigned k = 0; k < num_of_regions; ++k)
    {
        Clause *cl = create_new_clause(formula);
        for (unsigned p = 0; p < num_of_products; ++p)
        {
            add_literal_to_clause(cl, true, MAIN_PRODUCT, k, p);
        }
    }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že v každém regionu
 * je produkován nejvýše jeden hlavní produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void all_regions_max_one_main_product(CNF *formula, unsigned num_of_regions, unsigned num_of_products)
{
    assert(formula != NULL);
    assert(num_of_regions > 0);

    for (unsigned k = 0; k < num_of_regions; ++k)
    {
        for (unsigned p_1 = 0; p_1 < num_of_products; ++p_1)
        {
            for (unsigned p_2 = 0; p_2 < num_of_products; ++p_2)
            {
                if (p_1 >= p_2)
                {
                    continue;
                }
                Clause *cl = create_new_clause(formula);
                add_literal_to_clause(cl, false, MAIN_PRODUCT, k, p_1);
                add_literal_to_clause(cl, false, MAIN_PRODUCT, k, p_2);
            }
        }
    }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že v každém regionu
 * je produkován nejvýše jeden vedlejší produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void all_regions_max_one_side_product(CNF *formula, unsigned num_of_regions, unsigned num_of_products)
{
    assert(formula != NULL);
    assert(num_of_regions > 0);

    for (unsigned k = 0; k < num_of_regions; ++k)
    { // Pro každý kraj
        for (unsigned p1 = 0; p1 < num_of_products; ++p1)
        {
            for (unsigned p2 = p1 + 1; p2 < num_of_products; ++p2)
            { // Pro každý pár různých produktů
                Clause *cl = create_new_clause(formula);
                add_literal_to_clause(cl, false, SIDE_PRODUCT, k, p1); // ¬v_{k,p1}
                add_literal_to_clause(cl, false, SIDE_PRODUCT, k, p2); // ¬v_{k,p2}
            }
        }
    }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že v každém regionu
 * se hlavní a vedlejší produkt liší
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void main_side_products_different(CNF *formula, unsigned num_of_regions, unsigned num_of_products)
{
    assert(formula != NULL);
    assert(num_of_regions > 0);

    for (unsigned k = 0; k < num_of_regions; ++k)
    { // Pro každý kraj
        for (unsigned p = 0; p < num_of_products; ++p)
        { // Pro každý produkt
            Clause *cl = create_new_clause(formula);
            add_literal_to_clause(cl, false, MAIN_PRODUCT, k, p); // ¬h_{k,p}
            add_literal_to_clause(cl, false, SIDE_PRODUCT, k, p); // ¬v_{k,p}
        }
    }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že
 * sousední regiony nesdílejí hlavní produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 * @param neighbours seznamy sousedů
 */
void neighbour_regions_different_main_products(CNF *formula, unsigned num_of_regions, unsigned num_of_products, const NeighbourLists *neighbours)
{
    assert(formula != NULL);
    assert(num_of_regions > 0);
    assert(neighbours != NULL);

    for (unsigned k1 = 0; k1 < num_of_regions; ++k1)
    { // Pro každý kraj k1
        for (unsigned k2 = k1 + 1; k2 < num_of_regions; ++k2)
        { // Pro každý kraj k2 (kde k2 > k1)
            if (are_neighbours(neighbours, k1, k2))
            { // Pokud jsou sousedé
                for (unsigned p = 0; p < num_of_products; ++p)
                { // Pro každý produkt
                    Clause *cl = create_new_clause(formula);
                    add_literal_to_clause(cl, false, MAIN_PRODUCT, k1, p); // ¬h_{k1,p}
                    add_literal_to_clause(cl, false, MAIN_PRODUCT, k2, p); // ¬h_{k2,p}
                }
            }
        }
    }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že
 * každý produkt je v některém regionu hlavním produktem.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void all_products_at_least_once_main_products(CNF *formula, unsigned num_of_regions, unsigned num_of_products)
{
    assert(formula != NULL);
    assert(num_of_regions > 0);

    for (unsigned p = 0; p < num_of_products; ++p)
    {
        Clause *cl = create_new_clause(formula);
        for (unsigned k = 0; k < num_of_regions; ++k)
        {
            add_literal_to_clause(cl, true, MAIN_PRODUCT, k, p);
        }
    }
}

/** Funkce vytvářející klauzule ošetřující podmínku,
 * že v hlavním regionu (v regionu 0) neexistuje žádný vedlejší produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void no_side_product_in_main_region(CNF *formula, unsigned num_of_regions, unsigned num_of_products)
{
    assert(formula != NULL);
    assert(num_of_regions > 0);

    for (unsigned p = 0; p < num_of_products; ++p)
    {
        Clause *cl = create_new_clause(formula);
        add_literal_to_clause(cl, false, SIDE_PRODUCT, 0, p);
    }
}

/** Funkce vytvářející klauzule ošetřující podmínku,
 * že produkt produkovaný v hlavním regionu (v regionu 0) jako hlavní produkt
 * je ještě v některém regionu produkován jako vedlejší.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void main_region_main_product_as_side_product_elsewhere(CNF *formula, unsigned num_of_regions, unsigned num_of_products)
{
    assert(formula != NULL);
    assert(num_of_regions > 0);

    // Pokud je pouze jeden region, podmínka nemá smysl (není "elsewhere")
    if (num_of_regions == 1)
    {
        return;
    }

    // Pro každý produkt p
    for (unsigned p = 0; p < num_of_products; ++p)
    {
        Clause *cl = create_new_clause(formula);

        // Přidáme negaci hlavního produktu v hlavním regionu (h_{0,p})
        add_literal_to_clause(cl, false, MAIN_PRODUCT, 0, p);

        // Přidáme disjunkci všech regionů k > 0, kde p může být vedlejší produkt
        for (unsigned k = 1; k < num_of_regions; ++k)
        {
            add_literal_to_clause(cl, true, SIDE_PRODUCT, k, p);
        }
    }
}

/** Bonusová funkce k projektu
 * @return vrací bonusovou odpověď
 */
char *bonus(void)
{

    // Doplňte správný řetězec
    return "";
}
