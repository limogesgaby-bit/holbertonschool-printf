# 0x11. C - printf

Reproduction de la fonction `printf` de la bibliothèque standard C, écrite à partir de zéro. La fonction `_printf` lit une chaîne de format caractère par caractère, affiche les caractères simples tels quels, et délègue chaque spécificateur (`%c`, `%s`, `%d`…) à une fonction dédiée via une table de dispatch.

## Spécificateurs gérés

| Spécificateur | Rôle | Fonction |
|---|---|---|
| `%c` | caractère | `print_char` |
| `%s` | chaîne (affiche `(null)` si NULL) | `print_string` |
| `%%` | caractère `%` | `handle_mod` |
| `%d`, `%i` | entier signé | `print_int` |
| `%u` | entier non signé, base 10 | `print_unsigned` |
| `%o` | base 8 | `print_octal` |
| `%x` | base 16, minuscules | `print_hex` |
| `%X` | base 16, majuscules | `print_hex_upper` |

Valeur de retour : nombre de caractères affichés, ou `-1` en cas d'erreur (format `NULL`, `%` en fin de chaîne).

## Fichiers

| Fichier | Contenu |
|---|---|
| `main.h` | Prototypes et structure `spec_t` |
| `printf.c` | `_printf` et `print_int` |
| `functions.c` | `_putchar`, `print_char`, `print_string`, `handle_mod` |
| `numbers.c` | `print_base` et les conversions `%u`, `%o`, `%x`, `%X` |
| `main.c` | Fichier de test, **à ne pas rendre** |

## Fonctionnement

### Schéma de la boucle de `_printf`

```mermaid
flowchart TD
    A["_printf(format, ...)"] --> B["Boucle sur format<br/>for (i = 0; format[i]; i++)"]
    B --> C{"Caractère == '%' ?"}
    C -- Non --> D["_putchar(c)"]
    C -- Oui --> E["Lit le suivant<br/>format[i+1]"]
    E --> F{"Connu dans specs[] ?"}
    F -- Oui --> G["Appel fonction(&args)"]
    F -- Non --> H["_putchar('%') puis c"]
    D --> I["i++"]
    G --> I
    H --> I
    I --> B
    B -- fin de chaîne --> J["return (length)"]
```

### Points clés

- **Table de dispatch** : `specs[]` associe chaque caractère à sa fonction. Une boucle de recherche remplace une longue chaîne de `if`.
- **`va_list` par pointeur** : chaque `va_arg` fait avancer la liste. Les fonctions reçoivent `&args` pour que l'avancée soit visible dans `_printf`.
- **Récursion dans `print_base`** : la fonction descend jusqu'au chiffre de gauche, puis affiche en remontant. Les chiffres sortent donc dans le bon ordre.
- **Entiers négatifs** : `print_int` calcule `-(unsigned int)n`. Le cast est fait avant l'opposé pour éviter le dépassement de capacité sur `INT_MIN`.

## Compilation

```bash
gcc -Wall -Wextra -pedantic -Werror -std=gnu89 *.c -o printf
```

## Utilisation

```c
#include "main.h"

int main(void)
{
	int len;

	len = _printf("Caractère: [%c], chaîne: [%s], entier: [%d]\n", 'H', "salut", -42);
	_printf("Nombre de caractères: %d\n", len);
	return (0);
}
```

## Points d'attention

- **Ordre d'évaluation** : dans le cas d'un spécificateur inconnu, l'écriture `_putchar('%') + _putchar(format[i])` est à éviter. L'ordre d'évaluation des opérandes de `+` n'est pas défini en C, donc les deux caractères peuvent sortir dans le mauvais ordre. Correction :
  ```c
  length += _putchar('%');
  length += _putchar(format[i]);
  ```
- **Erreurs d'écriture** : `_putchar` peut renvoyer `-1` si `write` échoue, mais `_printf` ne le vérifie pas encore.

## Auteur

- Gabriel