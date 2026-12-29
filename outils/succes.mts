// npx tsx outils/succes.mts ../RzParty > /tmp/succes.txt : la liste du site, à comparer avec « make test SITE_SUCCES=/tmp/succes.txt »
import { resolve } from "node:path";
const s = await import(resolve(process.argv[2] ?? "../RzParty", "packages/shared/src/index.ts"));
for (const x of s.SUCCES) console.log([x.name, x.goal, x.target, x.reward ? { ...s.AVATAR_HATS, ...s.AVATAR_EXTRAS }[x.reward.value] : ""].join("|"));
