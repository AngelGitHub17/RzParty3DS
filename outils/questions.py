"""python3 outils/questions.py <dossier du dépôt rzparty> : recopie les questions du quiz."""
import re, sys
t=open(sys.argv[1]+'/packages/shared/src/partyModes.ts').read()
q=re.findall(r'\{ text: "([^"]+)", options: \[([^\]]+)\] \}',t); print(len(q))
o='// Questions du Quiz entre amis, reprises de packages/shared/src/partyModes.ts de RzParty (%s = la vedette). Écrit par outils/questions.py\n#include "moteur.h"\nconst QuestionAmis QUESTIONS[30] = {\n'
for a,b in q[:30]:
    o+='\t{"%s", {%s}},\n'%(a.replace('%','%%').replace('{name}','%s'),b.strip().rstrip(','))
open('source/questions.c','w').write(o+'};\n')
