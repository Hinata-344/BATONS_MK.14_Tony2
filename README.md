# BATONS MK.14 — Tony2

障害物をよけ、撫でると反応する小型四足ロボット。

<img src="images/main.jpg" width="420" alt="MK.14">

- 資料の日付: 2023-04-03
- 作者: 三好陽向 (Hinata Miyoshi)

## 概要

- 超音波センサーで前方10cm以内を検知すると、下がって旋回
- それ以外は前進
- タッチ検知で「なで」モーション

## ハードウェア

| 項目 | 内容 |
|---|---|
| 超音波センサー(HC-SR04) | Trig A0 / Echo D12 |
| タッチ検知 | A1(出力) / A2(入力) |
| サーボ×4 | D10 / D8 / D5 / D4 (servo1〜4) |
| 電源 | 単4電池×4+9V電池 |

## プログラム

- [`firmware/Tony2/Tony2.ino`](firmware/Tony2/Tony2.ino) — 自律歩行

使用ライブラリ: Servo

Pagesで保管していたコードを `.ino` に書き出したもの。再ビルドは未確認。

## ギャラリー

<img src="images/01.jpg" width="420">
<img src="images/02.jpg" width="420">
<img src="images/03.jpg" width="420">
<img src="images/04.jpg" width="420">
<img src="images/05.jpg" width="420">

## BATONSシリーズ

[MK.1](https://github.com/Hinata-344/BATONS_MK.1_FOS) / [MK.2](https://github.com/Hinata-344/BATONS_MK.2) / [MK.3](https://github.com/Hinata-344/BATONS_MK.3_MAICR) / [MK.4](https://github.com/Hinata-344/BATONS_MK.4_QWPR) / [MK.5](https://github.com/Hinata-344/BATONS_MK.5_Tricycle) / [MK.6](https://github.com/Hinata-344/BATONS_MK.6_QuickBlast) / [MK.7](https://github.com/Hinata-344/BATONS_MK.7_RhinoBike) / [MK.8](https://github.com/Hinata-344/BATONS_MK.8_BigLion) / [MK.9](https://github.com/Hinata-344/BATONS_MK.9_TankGun) / [MK.10](https://github.com/Hinata-344/BATONS_MK.10_WildRush) / [MK.11](https://github.com/Hinata-344/BATONS_MK.11_Diablo) / [MK.12](https://github.com/Hinata-344/BATONS_MK.12_Advance) / [MK.13](https://github.com/Hinata-344/BATONS_MK.13_TinyCompanion) / **MK.14** / [MK.15](https://github.com/Hinata-344/BATONS_MK.15_RollingShell) / [MK.16](https://github.com/Hinata-344/BATONS_MK.16_SparkleChaser) / [MK.17](https://github.com/Hinata-344/BATONS_MK.17_Beak) / [MK.18](https://github.com/Hinata-344/BATONS_MK.18_Gobbler) / [MK.19](https://github.com/Hinata-344/BATONS_MK.19)
