#!/usr/bin/env python3
#
# ORYTI Media Center
# ORYTI Send
# Copyright (c) 2009 team-oryti
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
#

import sys, os
import getopt
from socket import *
from time import sleep
try:
    from oryti.oryticlient import *
except:
    sys.path.append(os.path.join(os.path.realpath(os.path.dirname(__file__)), '../../lib/python'))
    from oryticlient import *

TYPE_MOUSE = 'mouse'
TYPE_NOTIFICATION = 'notification'
TYPE_LOG = 'log'
TYPE_ACTION = 'action'
TYPE_BUTTON = 'button'
TYPE_DELAY = 'delay'

log_map = {
    "LOGDEBUG": LOGDEBUG,
    "LOGINFO": LOGINFO,
    "LOGWARNING": LOGWARNING,
    "LOGERROR": LOGERROR,
    "LOGFATAL": LOGFATAL,
}

def usage():
    print("Usage")
    print("\toryti-send [OPTION] --action=ACTION")
    print("\toryti-send [OPTION] --button=BUTTON")
    print('Example')
    print('\toryti-send --host=192.168.0.1 --port=9777 --action="Quit"')
    print("Options")
    print("\t-?, --help\t\t\tWill bring up this message")
    print("\t--host=HOST\t\t\tChoose what HOST to connect to (default=localhost)")
    print("\t--port=PORT\t\t\tChoose what PORT to connect to (default=9777)")
    print("\t--keymap=KEYMAP\t\t\tChoose which KEYMAP to use for key presses (default=KB)")
    print('\t--button=BUTTON\t\t\tSends a key press event to Oryti, this option can be added multiple times to create a macro')
    print('\t--mouse=X,Y\t\t\tSends the mouse position to Oryti')
    print("\t--log=MESSAGE\t\t\tSends a log message to Oryti")
    print("\t--loglevel=LEVEL\t\tSets the log level when using --log= (default=LOGDEBUG)")
    print("\t--notification=MESSAGE\t\tSends a notification to Oryti")
    print('\t-a ACTION, --action=ACTION\tSends an action to Oryti, this option can be added multiple times to create a macro')
    print('\t-d T, --delay=T\t\t\tWaits for T ms, this option can be added multiple times to create a macro')
    pass

def main():
    try:
        opts, args = getopt.getopt(sys.argv[1:], "?pa:d:v", ["help", "host=", "port=", "keymap=", "button=", "mouse=", "log=", "loglevel=", "notification=", "action=", "delay="])
    except getopt.GetoptError as err:
        # print help information and exit:
        print(str(err)) # will print something like "option -a not recognized"
        usage()
        sys.exit(2)
    ip = "localhost"
    port = 9777
    keymap = "KB"
    loglevel = LOGDEBUG
    actions = []
    verbose = False
    for o, a in opts:
        if o in ("-?", "--help"):
            usage()
            sys.exit()
        elif o == "--host":
            ip = a
        elif o == "--port":
            port = int(a)
        elif o == "--keymap":
            keymap = a
        elif o == "--button":
            actions.append({'type': TYPE_BUTTON, 'content': a})
        elif o == "--mouse":
            actions.append({'type': TYPE_MOUSE, 'content': a})
        elif o == "--log":
            actions.append({'type': TYPE_LOG, 'content': a})
        elif o == "--loglevel":
            loglevel = log_map.get(a)
        elif o == "--notification":
            actions.append({'type': TYPE_NOTIFICATION, 'content': a})
        elif o in ("-a", "--action"):
            actions.append({'type': TYPE_ACTION, 'content': a})
        elif o in ("-d", "--delay"):
            actions.append({'type': TYPE_DELAY, 'content': int(a)})
        else:
            assert False, "unhandled option"

    addr = (ip, port)
    sock = socket(AF_INET,SOCK_DGRAM)

    if len(actions) == 0:
        usage()
        sys.exit(0)

    for action in actions:
        print('Sending: %s' % action)
        if action['type'] == TYPE_ACTION:
            packet = PacketACTION(actionmessage=action['content'], actiontype=ACTION_BUTTON)
        elif action['type'] == TYPE_BUTTON:
            packet = PacketBUTTON(code=0, repeat=0, down=1, queue=1, map_name=keymap, button_name=action['content'], amount=0)
        elif action['type'] == TYPE_MOUSE:
            x = int(action['content'].split(',')[0])
            y = int(action['content'].split(',')[1])
            packet = PacketMOUSE(x=x, y=y)
        elif action['type'] == TYPE_DELAY:
            time.sleep(action['content'] / 1000.0)
            continue
        elif action['type'] == TYPE_LOG:
            packet = PacketLOG(loglevel=loglevel, logmessage=action['content'], autoprint=False)
        elif action['type'] == TYPE_NOTIFICATION:
            packet = PacketNOTIFICATION(title='oryti-send', message=action['content'])
        packet.send(sock, addr, uid=0)

if __name__=="__main__":
    main()
