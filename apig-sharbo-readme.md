# In the project's root directory run the following:
```shell
qmk compile -kb dztech/dz60rgb/v2 -km apig-sharbo
```
# To generate keymap.json, run the following from root:
```shell
qmk c2json -kb dztech/dz60rgb/v2 -km apig-sharbo -o keyboards/dztech/dz60rgb/keymaps/apig-sharbo/apig-sharbo-keymap.json keyboards/dztech/dz60rgb/keymaps/apig-sharbo/keymap.c
```
