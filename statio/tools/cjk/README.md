# Chinese and Japanese fonts for STATIO.LNG

`tools/gen_lang.py` draws the Chinese and Japanese characters from two Noto
fonts, both under the SIL Open Font License 1.1 (`OFL.txt` here):

- `NotoSansSC[wght].ttf`, Noto Sans SC (Simplified Chinese)
- `NotoSansJP[wght].ttf`, Noto Sans JP (Japanese)

Get the variable-weight files from the Google Fonts repository
(github.com/google/fonts, folders `ofl/notosanssc` and `ofl/notosansjp`) and
put them in this folder, or point `CJK_FONTS` at the folder that holds them.
They are not committed because of their size (27 MB together).

The files used for the 1.4.0 release:

    c2f3b4d463500a2ddcd3849cded1fceeb9fd6d1c32e6cbecd568453ba50fc68f  NotoSansJP[wght].ttf
    a3041811a78c361b1de50f953c805e0244951c21c5bd412f7232ef0d899af0da  NotoSansSC[wght].ttf
