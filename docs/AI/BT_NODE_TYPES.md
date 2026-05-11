# namespace: PEngine::AI; classes: BTN_BTNCB_*, BTN_Wait

## Overview
| class object | AI | copyable and moveable | instantiable |
|--------------|----|-----------------------|--------------|

These classes are the default behaviour tree nodes that come with the engine. Most of these nodes are responcible for acting as the means of control flow withing the tress while othere are responceible for masking the status of the nodes bellow them or forcing a wait time between behaviour tree actions. 


<br>

## Types
All types should be in PEngine::AI

| Types                                                                                      | Meaning                                                                                                                                                                                                    |
|--------------------------------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| class BTN_BTNCB_Sequance : public virtual BTN_BehaviourTreeNodeChildBearing                | Exacutes the child nodes in order of being added. Exacution will move on to the next node when the current one is no longer pending or running but if the current node failed exacution will end insted.   |
| class BTN_BTNCB_SequanceMemory : public virtual BTN_BehaviourTreeNodeChildBearing          | Dose the same as sequence but reseating it dosen't reset the index of the current child being processed.                                                                                                   |
| class BTN_BTNCB_Fallback : public virtual BTN_BehaviourTreeNodeChildBearing                | Exacutes the child nodes in order of being added. Exacution will move on to the next node when the current one is no longer pending or running but if the current node succeded exacution will end insted. |
| class BTN_BTNCB_FallbackMemory : public virtual BTN_BehaviourTreeNodeChildBearing          | Dose the same as fallback but reseating it dosent rest the index of the child currently being processed.                                                                                                   |
| class BTN_BTNCB_ChildConditional : public virtual BTN_BehaviourTreeNodeChildBearing        | Waits for the firs child node to return success or failure as its state and if success is returned it will exacute the second child if not it will exacute the third child if there is one.                |
| class BTN_BTNCB_ChildConditionalMemory : public virtual BTN_BehaviourTreeNodeChildBearing  | Like child condition and all the other memory nodes.                                                                                                                                                       |
| class BTN_Wait : public virtual BehaviourTreeNode                                          | Halts exacution of the tree while still allowing eveything else to exacute as normal but once the wait time has elapsed it will then allow tree exacution once again.                                      |
| class BTN_BTNCB_DecoratorInvert : public virtual BTN_BehaviourTreeNodeChildBearing         | If the node bellow this has success as its state this will have failure as its state and vise versa.                                                                                                       |
| class BTN_BTNCB_DecoratorAlwaysFail : public virtual BTN_BehaviourTreeNodeChildBearing     | Will always return failure as its state if node bellow it is not running or pending.                                                                                                                       |
| class BTN_BTNCB_DecoratorAlwaysSuccess : public virtual BTN_BehaviourTreeNodeChildBearing  | Will always return success as its state if node bellow it is not running or pending.                                                                                                                       |


<br>

## Example of a behavior tree in a graph like format:
![](graphics_done/treeExample.png)

<br>


## Revisions/Updates
All updates, revisions and bug fixes to component go here

| Revision                                | Description                                                                                                                                                                                                                 |
|-----------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| version 1.0.0                           | Created base behaviour tree control flow nodes.                                                                                                                                                                             |
| version 2.0.0                           | Added decorators, which are nodes that can mask the status of the nodes bellow them, and added a wait node. Both were added because they are a fairly common feature witing game engines that incoprarate behaviour trees.  |
| version 3.0.0                           | Added memory nodes.                                                                                                                                                                                                         |


<br>


>Section Owner: Kyle Edwards, e017770n@student.staffs.ac.uk | First Created: 10/4/2026 Last Updated: 11/5/2026.