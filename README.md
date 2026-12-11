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
raiz deste repositório é `draculad_lpanebr.hex`. Compilar só gera o arquivo.
Para instalá-lo, grave cada metade por USB.

## Gravar as metades

As duas metades usam o mesmo firmware. Cada controladora guarda seu lado
(esquerdo ou direito) na EEPROM com `EE_HANDS`. Se o teclado já reconhece os
lados corretamente, siga **Atualizar o layout**.

### Atualizar o layout

1. Conecte a metade esquerda diretamente ao computador por USB e execute
   o comando abaixo na raiz deste repositório.
2. Quando aparecer `Waiting for USB serial port`, pressione o botão de reset da
   metade conectada para entrar no bootloader. Aguarde o `avrdude` concluir
   a gravação e a verificação.
3. Passe o USB para a metade direita e repita os passos com o mesmo comando.

```sh
qmk flash -kb draculad -km lpanebr -bl avrdude
```

Cada execução atualiza a metade conectada por USB e preserva o lado gravado
na EEPROM. Ao terminar, o teclado pode ser usado com o USB em qualquer lado.

### Configurar ou corrigir o lado de uma controladora

Use o comando correspondente ao lado físico quando a controladora for nova
ou quando a identidade tiver sido apagada ou estiver incorreta. Siga o mesmo
procedimento de USB e reset acima. O comando já grava o firmware e o lado na
mesma operação.

```sh
# Metade esquerda
qmk flash -kb draculad -km lpanebr -bl avrdude-split-left

# Metade direita
qmk flash -kb draculad -km lpanebr -bl avrdude-split-right
```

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

O painel usa uma transação entre as metades, por isso ambas precisam da mesma
versão do firmware. Guardar um HEX conhecido antes de atualizar permite a
reversão pelo bootloader normal.
