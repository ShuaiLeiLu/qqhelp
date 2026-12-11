// rea decompile_all
// name: FUN_0049d784
// address: 0x49d784
// body: available
// range: 0x49d784-0x49db00 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0049d784(int *param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  uint local_c;
  uint local_8;
  
  if ((((param_1 == (int *)0x0) || (param_1[7] == 0)) || (4 < param_2)) || (param_2 < 0)) {
    uVar2 = 0xfffffffe;
  }
  else {
    puVar1 = (undefined4 *)param_1[7];
    if (((param_1[3] == 0) || ((*param_1 == 0 && (param_1[1] != 0)))) ||
       ((puVar1[1] == 0x29a && (param_2 != 4)))) {
      param_1[6] = (int)&DAT_007773ff;
      uVar2 = 0xfffffffe;
    }
    else if (param_1[4] == 0) {
      param_1[6] = (int)&DAT_007773ff;
      uVar2 = 0xfffffffb;
    }
    else {
      *puVar1 = param_1;
      iVar3 = *(int *)((int)puVar1 + 0x1a);
      *(int *)((int)puVar1 + 0x1a) = param_2;
      if (puVar1[1] == 0x2a) {
        local_8 = *(int *)((int)puVar1 + 0x76) + -1 >> 1;
        if (3 < local_8) {
          local_8 = 3;
        }
        local_c = ((*(int *)((int)puVar1 + 0x22) + -8) * 0x10 + 8) * 0x100 | local_8 << 6;
        if (*(int *)((int)puVar1 + 0x5e) != 0) {
          local_c = local_c | 0x20;
        }
        puVar1[1] = 0x71;
        FUN_0049d690(puVar1,local_c + (0x1f - local_c % 0x1f));
        if (*(int *)((int)puVar1 + 0x5e) != 0) {
          FUN_0049d690(puVar1,(uint)param_1[0xc] >> 0x10);
          FUN_0049d690(puVar1,param_1[0xc] & 0xffff);
        }
        param_1[0xc] = 1;
      }
      if (puVar1[4] == 0) {
        if (((param_1[1] == 0) && (param_2 <= iVar3)) && (param_2 != 4)) {
          param_1[6] = (int)&DAT_007773ff;
          return 0xfffffffb;
        }
      }
      else {
        FUN_0049d6d0(param_1);
        if (param_1[4] == 0) {
          *(undefined4 *)((int)puVar1 + 0x1a) = 0xffffffff;
          return 0;
        }
      }
      if ((puVar1[1] == 0x29a) && (param_1[1] != 0)) {
        param_1[6] = (int)&DAT_007773ff;
        uVar2 = 0xfffffffb;
      }
      else {
        if (((param_1[1] != 0) || (*(int *)((int)puVar1 + 0x66) != 0)) ||
           ((param_2 != 0 && (puVar1[1] != 0x29a)))) {
          iVar3 = (*(code *)(&PTR_LAB_00777389)[*(int *)((int)puVar1 + 0x76) * 3])(puVar1,param_2);
          if ((iVar3 == 2) || (iVar3 == 3)) {
            puVar1[1] = 0x29a;
          }
          if ((iVar3 == 0) || (iVar3 == 2)) {
            if (param_1[4] == 0) {
              *(undefined4 *)((int)puVar1 + 0x1a) = 0xffffffff;
            }
            return 0;
          }
          if (iVar3 == 1) {
            if (param_2 == 1) {
              FUN_004a1bc8(puVar1);
            }
            else {
              FUN_004a1aa0(puVar1,0,0,0);
              if (param_2 == 3) {
                *(undefined2 *)
                 (*(int *)((int)puVar1 + 0x36) + -2 + *(int *)((int)puVar1 + 0x3e) * 2) = 0;
                FUN_0049c9cc();
              }
            }
            FUN_0049d6d0(param_1);
            if (param_1[4] == 0) {
              *(undefined4 *)((int)puVar1 + 0x1a) = 0xffffffff;
              return 0;
            }
          }
        }
        if (param_2 == 4) {
          if (puVar1[5] == 0) {
            FUN_0049d690(puVar1,(uint)param_1[0xc] >> 0x10);
            FUN_0049d690(puVar1,param_1[0xc] & 0xffff);
            FUN_0049d6d0(param_1);
            puVar1[5] = 0xffffffff;
            uVar2 = 0;
            if (puVar1[4] == 0) {
              uVar2 = 1;
            }
          }
          else {
            uVar2 = 1;
          }
        }
        else {
          uVar2 = 0;
        }
      }
    }
  }
  return uVar2;
}

