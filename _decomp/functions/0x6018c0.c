// rea decompile_all
// name: FUN_006018c0
// address: 0x6018c0
// body: available
// range: 0x6018c0-0x601b2f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_006018c0(int *param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  if ((((param_1 == (int *)0x0) || (param_1[7] == 0)) || (4 < param_2)) || (param_2 < 0)) {
    uVar2 = 0xfffffffe;
  }
  else {
    puVar1 = (undefined4 *)param_1[7];
    if (((param_1[3] == 0) || ((*param_1 == 0 && (param_1[1] != 0)))) ||
       ((puVar1[1] == 0x29a && (param_2 != 4)))) {
      param_1[6] = (int)PTR_s_stream_error_007832a8;
      uVar2 = 0xfffffffe;
    }
    else if (param_1[4] == 0) {
      uVar2 = 0xfffffffb;
      param_1[6] = (int)PTR_s_buffer_error_007832b4;
    }
    else {
      *puVar1 = param_1;
      iVar4 = puVar1[8];
      puVar1[8] = param_2;
      if (puVar1[1] == 0x2a) {
        uVar3 = puVar1[0x1f] + -1 >> 1;
        if (3 < uVar3) {
          uVar3 = 3;
        }
        uVar3 = ((puVar1[10] + -8) * 0x10 + 8) * 0x100 | uVar3 << 6;
        if (puVar1[0x19] != 0) {
          uVar3 = uVar3 | 0x20;
        }
        puVar1[1] = 0x71;
        FUN_00601844(puVar1,uVar3 + (0x1f - uVar3 % 0x1f));
        if (puVar1[0x19] != 0) {
          FUN_00601844(puVar1,(uint)param_1[0xc] >> 0x10);
          FUN_00601844(puVar1,param_1[0xc] & 0xffff);
        }
        param_1[0xc] = 1;
      }
      if (puVar1[5] == 0) {
        if (((param_1[1] == 0) && (param_2 <= iVar4)) && (param_2 != 4)) {
          param_1[6] = (int)PTR_s_buffer_error_007832b4;
          return 0xfffffffb;
        }
      }
      else {
        FUN_0060186c(param_1);
        if (param_1[4] == 0) {
          puVar1[8] = 0xffffffff;
          return 0;
        }
      }
      if ((puVar1[1] == 0x29a) && (param_1[1] != 0)) {
        uVar2 = 0xfffffffb;
        param_1[6] = (int)PTR_s_buffer_error_007832b4;
      }
      else {
        if (((param_1[1] != 0) || (puVar1[0x1b] != 0)) || ((param_2 != 0 && (puVar1[1] != 0x29a))))
        {
          iVar4 = (*(code *)(&PTR_FUN_007832c8)[puVar1[0x1f] * 3])(puVar1,param_2);
          if ((iVar4 == 2) || (iVar4 == 3)) {
            puVar1[1] = 0x29a;
          }
          if ((iVar4 == 0) || (iVar4 == 2)) {
            if (param_1[4] == 0) {
              puVar1[8] = 0xffffffff;
            }
            return 0;
          }
          if (iVar4 == 1) {
            if (param_2 == 1) {
              FUN_00603ab4(puVar1);
            }
            else {
              FUN_006039f8(puVar1,0,0,0);
              if (param_2 == 3) {
                *(undefined2 *)(puVar1[0xf] + -2 + puVar1[0x11] * 2) = 0;
                FUN_006013ac();
              }
            }
            FUN_0060186c(param_1);
            if (param_1[4] == 0) {
              puVar1[8] = 0xffffffff;
              return 0;
            }
          }
        }
        if (param_2 == 4) {
          if (puVar1[6] == 0) {
            FUN_00601844(puVar1,(uint)param_1[0xc] >> 0x10);
            FUN_00601844(puVar1,param_1[0xc] & 0xffff);
            FUN_0060186c(param_1);
            puVar1[6] = 0xffffffff;
            uVar2 = 0;
            if (puVar1[5] == 0) {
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

