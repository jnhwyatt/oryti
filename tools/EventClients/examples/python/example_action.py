#!/usr/bin/env python3

# This is a simple example showing how you can send a key press event
# to ORYTI using the ORYTIClient class

import os
from socket import *
import sys

if os.path.exists("../../lib/python"):
    # try loading modules from source directory
    sys.path.append("../../lib/python")

    from oryticlient import *

    ICON_PATH = "../../icons/"
else:
    # fallback to system wide modules

    from oryti.oryticlient import *
    from oryti.defs import *

def main():

    host = "localhost"
    port = 9777

    # Create an ORYTIClient object and connect
    oryti = ORYTIClient("Example Remote", ICON_PATH + "/bluetooth.png")
    oryti.connect()

    # send a up key press using the xbox gamepad map "XG" and button
    # name "dpadup" ( see PacketBUTTON doc for more details)
    try:
        oryti.send_action(sys.argv[2], ACTION_BUTTON)
    except:
        try:
            oryti.send_action(sys.argv[1], ACTION_EXECBUILTIN)
        except Exception as e:
            print(str(e))
            oryti.send_action("ActivateWindow(ShutdownMenu)")


    # ok we're done, close the connection
    # Note that closing the connection clears any repeat key that is
    # active. So in this example, the actual release button event above
    # need not have been sent.
    oryti.close()

if __name__=="__main__":
    main()
