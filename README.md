# Epidle

This is the database of **[epidle.eu](https://epidle.eu)**, a daily guessing game about Epitech.

Every project, pool day and coding style error in the game comes from here.

## How to contribute

1. Fork this repo
2. Add or fix something
3. Run `python build.py`. If you see `Some things need a fix`, or any other error, fix it and run it again
4. Open a pull request. The same check runs on it, so it must be green

`Promos to complete` is not an error.

Once it's merged, it's in the game after midnight (Paris time).

## What you can do

| I want to add | Where | Help |
| --- | --- | --- |
| A project, or a code from a project | `projects/` | [Guide](projects/README.md) |
| A pool day, or its functions | `pool/` | [Guide](pool/README.md) |
| A coding style error, or a code with one | `coding-style/` | [Guide](coding-style/README.md) |

### The easy one: fill in the years

Projects change every year, and we don't know who had what. Look for the `"?"` in the `object.json` files:

```json
"first_promo": "?",
"last_promo": "?"
```

Replace them with the first and last promo that had the project:

```json
"first_promo": 2026,
"last_promo": "now"
```

`"now"` means the project still exists. If you're not sure, leave the `"?"`.

## Rules for codes

- One function, 30 lines max
- `.c` or `.cpp` files only, and just `.c` for coding style
- Project code: don't write the name of the project in it
- Coding style code: only one error, not two

## Found a mistake?

Fix it in a pull request, or [open an issue](https://github.com/KaitoMomota/epidle-database/issues).
