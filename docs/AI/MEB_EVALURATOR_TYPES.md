# namespace: PEngine::AI; abstract class: IntEvalInteface; classes: MEB_MN_*

## Overview
| class object | AI | copyable and moveable | instantiable |
|--------------|----|-----------------------|--------------|

These classes mostly consists evalurators that can be added MEBManagerAgent under an evaluration scope. evalurators are managers which can decied what managers are and aren't allowed to be exacuted. details about how they work can be found in AIBaseMEBEvalurators.h but they are not required here.


<br>

## Types
All types should be in PEngine::AI

| Types                                                            | Meaning                                                                                                                                                                       |
|------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| class IntEvalInteface                                            | A interface containing one function called ReturnIntForEvaluration that returns and int.                                                                                      |
| class MEB_MN_HighestEvalurator : public virtual MEBManagerNode   | An evalurator that uses the result returned from ReturnIntForEvaluration by other manager and then blocks all the mangers that didnt return the highest value from exacution. |
| class MEB_MN_LowestEvalurator : public virtual MEBManagerNode    | An evalurator that uses the result returned from ReturnIntForEvaluration by other manager and then blocks all the mangers that didnt return the lowest value from exacution.  |
| class MEB_MN_FirstUnblocked : public virtual MEBManagerNode      | Finds the first manager which didnt fail self evaluration and blocks every manager that isnt that one.                                                                        |
| class MEB_MN_LastUnblocked : public virtual MEBManagerNode       | Finds the last manager which didn't fail self evaluration and blocks every manager that isnt that one.                                                                        |
| class MEB_MN_BlackboardCondBlock : public virtual MEBManagerNode | Blocks every manager based on if one of the blackboard boolens provided to it equal false.                                                                                    |
| class MEB_MN_Alternate : public virtual MEBManagerNode           | Moves from one manager to the next one on every update and blocks all manager that arnt the one it selected. it will also skip over all manager that failed self evaluration. |


<br>

## Revisions/Updates
All updates, revisions and bug fixes to component go here

| Revision                                | Description % Rationale                                                                      |
|-----------------------------------------|----------------------------------------------------------------------------------------------|
| version 0.0.1                           | created base evalurators and designed them in such a manaer that they are simplsic and fast. |

<br>


>Section Owner: Kyle Edwards, e017770n@student.staffs.ac.uk | First Created: 17/3/2026 Last Updated: 17/3/2026.