---
title: 'Skinners can suspend and hibernate!'
date: 2008-09-22T04:00:00Z
author: Team ORYTI
---
Just wanted to make it aware to skinners (and people wanting to tweak keymap.xml) that it is possible since beta1 to controll power management through actions.  
 The usefull commands are:

 ORYTI.Shutdown() – Will trigger your default behaviour (setup in settings -\> system)  
 ORYTI.Quit() – Will quit ORYTI  
 ORYTI.Powerdown() – Will shutdown the system  
 ORYTI.Suspend() – will suspend the system  
 ORYTI.Hibernate() – Will hibernate the system

 So all the skinners out there, now go and make your skins suspend and hibernate compatible!

 disclaimer:

 On Xbox the ORYTI.Shutdown() is not choosable and will always powerdown the system.

 On Xbox the ORYTI.Quit() will do the same as ORYTI.Dashboard() and both work the same throughout the plattforms.

 On Xbox neither of ORYTI.Suspend() and ORYTI.Hibernate() will work due to hardware limitations, although they are perfectly safe to use (just won’t happen anything).

 On the roadmap for atlantis+1 I will hopefully add ORYTI.CanSuspend() ORYTI.CanHibernate() and ORYTI.CanPowerdown() so skinners don’t have to know which plattform can do what. Also to make it safe because it’s not a certain thing that all computer IRL can hibernate as it relies on HDD Space available.

 