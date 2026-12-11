// rea decompile_all
// name: FUN_0050caf8
// address: 0x50caf8
// body: available
// range: 0x50caf8-0x50cc49 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Type propagation algorithm not settling */

void FUN_0050caf8(int *param_1,int *param_2,uint param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  byte bVar9;
  int aiStackY_17fc [1519];
  uint local_30;
  int iStack_24;
  int iStack_20;
  int aiStack_1c [3];
  
  bVar9 = 0;
  iStack_24 = (**(code **)(*param_2 + 0x20))();
  iVar2 = (**(code **)(*param_2 + 0x2c))();
  FUN_00407b64(0xffffffff,0,0,&iStack_20,0);
  local_30 = param_3 & 0xffffff;
  iVar3 = FUN_00406858(*param_1);
  if (-1 < iStack_24 + -1) {
    iVar7 = 0;
    do {
      if (-1 < iVar2 + -1) {
        iVar6 = 0;
        iVar5 = iVar2;
        do {
          uVar4 = FUN_00522d20(param_2,iVar6,iVar7);
          if (uVar4 == local_30) {
            if (iStack_20 == -1) {
              aiStack_1c[1] = iVar6 + 1;
              aiStack_1c[2] = iVar7 + 1;
              iStack_20 = iVar6;
              aiStack_1c[0] = iVar7;
            }
            else {
              aiStack_1c[1] = aiStack_1c[1] + 1;
            }
          }
          else if (iStack_20 != -1) {
            FUN_00406a34(param_1,PTR_DAT_004ae350,1,iVar3 + 1);
            piVar1 = (int *)(*param_1 + iVar3 * 0x10);
            piVar8 = piVar1 + (uint)bVar9 * -2 + 1;
            *piVar1 = iStack_20;
            *piVar8 = *(int *)((int)aiStack_1c + (uint)bVar9 * 0xfffffff8);
            piVar8[(uint)bVar9 * -2 + 1] =
                 aiStackY_17fc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
            (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
                 (aiStackY_17fc + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1]
            ;
            iVar3 = iVar3 + 1;
            iStack_20 = -1;
          }
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      if (iStack_20 != -1) {
        FUN_00406a34(param_1,PTR_DAT_004ae350,1,iVar3 + 1);
        piVar1 = (int *)(*param_1 + iVar3 * 0x10);
        piVar8 = piVar1 + (uint)bVar9 * -2 + 1;
        *piVar1 = iStack_20;
        *piVar8 = *(int *)((int)aiStack_1c + (uint)bVar9 * 0xfffffff8);
        piVar8[(uint)bVar9 * -2 + 1] = aiStackY_17fc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9];
        (piVar8 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
             (aiStackY_17fc + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 0x5f9)[(uint)bVar9 * -2 + 1];
        iVar3 = iVar3 + 1;
        iStack_20 = -1;
      }
      iVar7 = iVar7 + 1;
      iStack_24 = iStack_24 + -1;
    } while (iStack_24 != 0);
  }
  return;
}

