import { readFile } from "node:fs/promises";

const workflow = new URL("../../.github/workflows/build.yml", import.meta.url);
const source = await readFile(workflow, "utf8");
const required = [
  "label: x86_64",
  "label: x86",
  "label: ARM64",
  "rid: win-x64",
  "rid: win-x86",
  "rid: win-arm64",
];
const missing = required.filter((entry) => !source.includes(entry));

if (missing.length > 0) {
  console.error("Missing Windows architecture entries:", missing.join(", "));
  process.exitCode = 1;
} else {
  console.log("Windows architecture matrix OK: x86_64, x86, ARM64");
}
