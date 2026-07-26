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
