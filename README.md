# QMK Userspace

Keymaps pessoais mantidos fora do repositório principal do
[QMK Firmware](https://github.com/qmk/qmk_firmware).

## Estrutura

- QMK home: `~/.local/src/qmk_firmware`
- Userspace: `~/Dropbox/github/lpanebr/qmk_userspace`
- Target: `draculad:lpanebr`

## Preparar uma instalação nova

Depois de instalar o QMK CLI e clonar este repositório no caminho acima:

```sh
# Baixa e configura o repositório principal do QMK
qmk setup -H "$HOME/.local/src/qmk_firmware"

# Aponta o QMK para este userspace
qmk config user.overlay_dir="$HOME/Dropbox/github/lpanebr/qmk_userspace"

# Confirma os caminhos e a configuração
qmk userspace-doctor
qmk userspace-list
```

## Compilar

```sh
cd "$HOME/Dropbox/github/lpanebr/qmk_userspace"
qmk userspace-compile
```

Ao final, deve aparecer `Build draculad:lpanebr [OK]`. O firmware gerado na
raiz deste repositório é `draculad_lpanebr.hex`.

## Gravar as metades

O Draculad usa `EE_HANDS`. O firmware é o mesmo nas duas metades, mas a
identidade esquerda/direita é gravada na EEPROM. Conecte e coloque em modo de
bootloader apenas a metade correspondente antes de executar o respectivo
comando:

```sh
# Metade esquerda
qmk flash -kb draculad -km lpanebr -bl avrdude-split-left

# Metade direita
qmk flash -kb draculad -km lpanebr -bl avrdude-split-right
```

Depois disso, qualquer uma das metades pode ser conectada diretamente ao
computador.

Não é necessário repetir esses comandos a cada alteração do layout: a
identidade fica na EEPROM. Para atualizações comuns, grave o firmware
normalmente; repita o comando `split-left` ou `split-right` se a EEPROM for
apagada ou se for necessário corrigir a identidade de uma metade.

## Painel RGB do Omarchy

O keymap Draculad inclui o módulo `draculad_rgb.c` para comunicação Raw HID
com o [Draculad RGB](https://github.com/lpanebr/omarchy-draculad-rgb).
A integração fica em `rules.mk` e `config.h`; `keymap.c` continua dedicado ao
layout. Os atalhos físicos RGB continuam funcionando.

Ajustes do painel são aplicados em RAM e salvos automaticamente após uma
pausa de 1 segundo, somente quando diferentes da EEPROM. A confirmação de
salvamento inclui as duas metades. O módulo usa os hooks
`keyboard_post_init_user`, `housekeeping_task_user`, `suspend_power_down_user`
e `suspend_wakeup_init_user`; novas funções nesses hooks precisam ser
combinadas com ele.

Para atualizar firmware mantendo a identidade `EE_HANDS` já configurada,
execute o mesmo comando uma vez em cada metade:

```sh
qmk flash -kb draculad -km lpanebr -bl avrdude
```

Os comandos `avrdude-split-left` e `avrdude-split-right` acima ficam reservados
à configuração/correção da identidade. Ambas as metades precisam do mesmo
build, pois o módulo acrescenta uma transação split. Guardar um HEX conhecido
antes de atualizar permite a reversão pelo bootloader normal.
