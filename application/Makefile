# name of your application
APPLICATION = AIT-PR-03

# Change this to your board if you want to build for a different board
BOARD ?= adafruit-feather-nrf52840-sense

# This has to be the absolute path to the RIOT base directory:
CurrentDirectory = $(CURDIR)/../
RIOTBASE ?= $(CurrentDirectory)/RIOT-AIT-PR

# Comment this out to disable code in RIOT that does safety checking
# which is not needed in a production environment but helps in the
# development process:
DEVELHELP ?= 1

# Change this to 0 show compiler invocation lines by default:
QUIET ?= 1

# main.c is kept at the project root; the other application sources live here.
SRC += $(CURDIR)/../main.c
SRC += $(wildcard $(CURDIR)/*.c)
INCLUDES += -I$(CURDIR)/..

# GNRC-based IPv6 networking used by gcoap and CoRE Resource Directory.
USEMODULE += netdev_default
USEMODULE += auto_init_gnrc_netif
USEMODULE += gnrc_ipv6_default
USEMODULE += gnrc_icmpv6_echo

# SAUL sensor/actuator registry and automatic device initialization.
USEMODULE += saul_default

# Direct GPIO access and button interrupt handling for the Feather Sense.
USEMODULE += periph_gpio
USEMODULE += periph_gpio_irq

# CoAP client/server support and the helper modules used by the gcoap CLI.
USEMODULE += gcoap
USEMODULE += od
USEMODULE += fmt
USEMODULE += netutils
USEMODULE += random
USEMODULE += uri_parser

# CoRE Resource Directory endpoint registration/discovery.
USEMODULE += cord_ep_standalone

# Interactive shell and timing support.
USEMODULE += shell
USEMODULE += shell_cmds_default
USEMODULE += ps
USEMODULE += ztimer
USEMODULE += ztimer_msec

include $(RIOTBASE)/Makefile.include
