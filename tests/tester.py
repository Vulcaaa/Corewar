#!/usr/bin/env python3
import subprocess
import sys
import os
import difflib

COREWAR = "./corewar"
REFERENCE = "./corewar_ref"

def run_corewar(executable, args):
    cmd = [executable] + args
    try:
        result = subprocess.run(
            cmd,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            timeout=10,
            text=True
        )
        return result.stdout.strip(), result.stderr.strip()
    except subprocess.TimeoutExpired:
        print(f"⏱️ Timeout avec {executable}")
        return None, None

def main():
    if len(sys.argv) < 2:
        print("Usage : ./tester.py [arguments à passer à corewar]")
        sys.exit(1)
    args = sys.argv[1:]
    if not os.path.isfile(COREWAR):
        print("❌ Erreur : binaire './corewar' introuvable.")
        sys.exit(1)
    if not os.path.isfile(REFERENCE):
        print("❌ Erreur : binaire './corewar_reference' introuvable.")
        sys.exit(1)
    print(f"🔍 Test avec arguments : {' '.join(args)}\n")
    ref_out, ref_err = run_corewar(REFERENCE, args)
    test_out, test_err = run_corewar(COREWAR, args)

    if ref_out is None or test_out is None:
        print("❌ Erreur lors de l'exécution.")
        sys.exit(1)

    if ref_out == test_out:
        print("✅ Test PASSÉ : sortie standard identique.")
    else:
        print("❌ Test ÉCHOUÉ : sortie différente (stdout) 🔽\n")
        diff = difflib.unified_diff(
            ref_out.splitlines(),
            test_out.splitlines(),
            fromfile="Référence",
            tofile="Ton programme",
            lineterm=""
        )
        print("\n".join(diff))
    if ref_err != test_err:
        print("\n⚠️ Différence dans les erreurs (stderr) 🔽\n")
        diff_err = difflib.unified_diff(
            ref_err.splitlines(),
            test_err.splitlines(),
            fromfile="Référence stderr",
            tofile="Ton programme stderr",
            lineterm=""
        )
        print("\n".join(diff_err))

if __name__ == "__main__":
    main()
