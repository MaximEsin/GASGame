# GASGame

Unreal Engine 5.6 C++ project built around the Gameplay Ability System (GAS): abilities, attributes, gameplay effects, hit reactions and attribute-driven UI.

## Requirements

- **Unreal Engine 5.6**
- **Visual Studio 2022** with the *Game development with C++* workload (or JetBrains Rider)
- **Git LFS** — `.uasset` / `.umap` files are stored in LFS. Run `git lfs install` once before cloning.

## Third-party assets (not included in the repository)

The characters use free Epic Games assets from **Fab**. They are excluded from the repository because of their size (~6 GB), so you need to add them yourself, otherwise characters will load without meshes and animations.

| Asset pack | Expected folder |
|---|---|
| **Paragon: Boris** | `Content/ParagonBoris` |
| **Paragon: Minions** | `Content/ParagonMinions` |

How to add them:

1. Open [Fab](https://www.fab.com) (or the Epic Games Launcher → Fab Library) and add **Paragon: Boris** and **Paragon: Minions** to your library (both are free).
2. In the Epic Games Launcher choose **Add to Project** for each pack and select this project (`GASGame`) with engine version 5.6.
3. Make sure the packs ended up exactly in `Content/ParagonBoris` and `Content/ParagonMinions` — the project's Blueprints reference assets by these paths. Do not rename or move the folders.

Both folders are listed in `.gitignore`, so they will not be committed by accident.

> **Optional:** the melee enemy mesh (`ParagonMinions/.../White_Camp_Minion/Meshes/Minion_melee`) ships without a Physics Asset. Gameplay hit detection uses the capsule and does not need it, but if you want mesh collision or ragdoll, right-click the mesh → **Create → Physics Asset → Create and Assign**.

## Building

1. Clone the repository (with Git LFS installed).
2. Add the asset packs as described above.
3. Right-click `GASGame.uproject` → **Generate Visual Studio project files**.
4. Open `GASGame.sln`, select the **Development Editor** configuration and build the `GASGame` project.
5. Open `GASGame.uproject`. The default map is `Content/GASGame/Maps/GASMap`.
