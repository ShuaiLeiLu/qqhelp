// rea decompile_all
// name: FUN_004cedcc
// address: 0x4cedcc
// body: available
// range: 0x4cedcc-0x4cf0e6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4cedee (push 0x4cf0e7 followed by fs-segment stack chaining); handler 0x4cf0e7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004cedcc(int *param_1,int param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int unaff_ESI;
  LONG *pLVar6;
  LONG *pLVar7;
  uint uVar8;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  byte bVar9;
  LONG aLStackY_17f0 [1519];
  undefined1 *puVar10;
  undefined4 local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  LONG aLStack_c [2];
  
  bVar9 = 0;
  local_20 = (undefined1 *)(aLStack_c + 2);
  iVar5 = 5;
  do {
    aLStack_c[1] = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_24 = &LAB_004cf0e7;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xffffffd8;
  pLVar6 = aLStack_c + 2;
  if (param_2 == 0) {
    param_2 = FUN_0043b8dc(*(undefined4 *)(param_1[0x8d] + 0x4c));
    pLVar6 = (LONG *)local_20;
  }
  local_20 = (undefined1 *)pLVar6;
  (**(code **)(**(int **)(param_2 + 0xc) + 8))(*(int **)(param_2 + 0xc),param_1[0x1a]);
  FUN_00436648(*(undefined4 *)(param_2 + 0x14),1);
  pLVar6 = (LONG *)((int)param_1 + (uint)bVar9 * -8 + 0x2ad);
  pLVar7 = pLVar6 + (uint)bVar9 * -2 + 1;
  aLStack_c[(uint)bVar9 * -2 + -1] = *pLVar6;
  aLStack_c[(uint)bVar9 * -2 + (uint)bVar9 * -2] = *pLVar7;
  (aLStack_c + (uint)bVar9 * -2 + (uint)bVar9 * -2)[(uint)bVar9 * -2 + 1] =
       pLVar7[(uint)bVar9 * -2 + 1];
  iVar5 = FUN_004cec2c(param_1);
  if (iVar5 != 2) goto LAB_004cee7e;
  cVar1 = FUN_0056e41c(param_1[0x8d],0);
  if (cVar1 != '\0') {
    iVar5 = FUN_0056d940(param_1[0x8d]);
    if (iVar5 == 0) goto LAB_004cee7e;
    iVar5 = FUN_0056d940(param_1[0x8d]);
    if (*(char *)(*(int *)(iVar5 + 0xbc) + 5) == '\0') goto LAB_004cee7e;
  }
  FUN_00407c24(aLStack_c + -2,1,1);
LAB_004cee7e:
  uVar2 = FUN_0051cb74(param_1,(char)param_1[0xa0]);
  uVar8 = uVar2 | 0x8040;
  if (*(char *)((int)param_1 + 0x209) != '\0') {
    uVar8 = uVar2 | 0x8050;
  }
  cVar1 = FUN_0045a80c(param_1);
  if (cVar1 != '\0') {
    uVar8 = uVar8 | 0x20000;
  }
  cVar1 = FUN_0056e41c(param_1[0x8d],0);
  if (cVar1 == '\0') {
    FUN_00436648(*(undefined4 *)(param_2 + 0x14),1);
    cVar1 = (**(code **)(*param_1 + 0x50))();
    if (cVar1 == '\0') {
      FUN_00407c24(aLStack_c + -2,1,1);
      FUN_00435d60(*(undefined4 *)(param_2 + 0xc),0xff000014);
      FUN_0045a1b0(param_1,&local_20);
      uVar4 = FUN_0040579c(local_20);
      FUN_004054d4(aLStack_c + -4,uVar4);
      uVar4 = FUN_00436ed0(param_2);
      FUN_00510dcc(uVar4,unaff_EDI,aLStack_c + -2);
      FUN_00407c24(aLStack_c + -2,0xffffffff,0xffffffff);
      FUN_00435d60(*(undefined4 *)(param_2 + 0xc),0xff000010);
      FUN_0045a1b0(param_1,&stack0xffffffd8);
      uVar4 = FUN_0040579c(local_28);
      FUN_004054d4(&local_24,uVar4);
      puVar10 = local_24;
      uVar4 = FUN_00436ed0(param_2);
      FUN_00510dcc(uVar4,puVar10,aLStack_c + -2);
    }
    else {
      uVar4 = 0x4cf07b;
      FUN_0045a1b0(param_1,aLStackY_17f0 + 0x5f0);
      uVar4 = FUN_0040579c(uVar4);
      FUN_004054d4(aLStackY_17f0 + 0x5f1,uVar4);
      uVar4 = FUN_00436ed0(param_2);
      FUN_00510dcc(uVar4,uVar8,aLStack_c + -2);
    }
  }
  else {
    FUN_004ced40(param_1,aLStack_c + -2,uVar8);
    cVar1 = (**(code **)(*param_1 + 0x50))();
    if (cVar1 != '\0') {
      iVar5 = FUN_0056d940(param_1[0x8d]);
      if (*(char *)(*(int *)(iVar5 + 0xbc) + 4) != '\0') {
        cVar1 = FUN_004045b4(param_1);
        if (cVar1 != '\0') {
          FUN_0045a1b0(param_1,aLStack_c + -3);
          if (((unaff_ESI != 0) && (*(char *)((int)param_1 + 0x271) != '\0')) &&
             ((char)param_1[0x9c] != '\0')) {
            InflateRect((LPRECT)(aLStack_c + -2),param_1[0x8f] + 1,param_1[0x8f]);
            iVar5 = FUN_0056d940(param_1[0x8d]);
            iVar5 = FUN_0043da8c(1,*(undefined4 *)
                                    (*(int *)(iVar5 + 0x7894) + 8 +
                                    *(int *)(param_1[0x8d] + 0x34) * 300));
            iVar3 = FUN_0056d940(param_1[0x8d]);
            FUN_00517188(param_2,aLStack_c + -2,
                         *(undefined4 *)
                          (*(int *)(iVar3 + 0x7894) + *(int *)(param_1[0x8d] + 0x34) * 300 + 0x10 +
                          iVar5 * 0x38));
          }
        }
      }
    }
  }
  puVar10 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_004cf0ee;
  local_24 = (undefined1 *)0x4cf0b6;
  FUN_004052dc(aLStackY_17f0 + 0x5f0,local_28,puVar10);
  local_24 = (undefined1 *)0x4cf0be;
  FUN_004052dc(aLStackY_17f0 + 0x5f1);
  local_24 = (undefined1 *)0x4cf0c6;
  FUN_004052dc(&stack0xffffffd8);
  local_24 = (undefined1 *)0x4cf0ce;
  FUN_004052dc(&local_24);
  local_24 = (undefined1 *)0x4cf0d6;
  FUN_004052dc(&local_20);
  local_24 = (undefined1 *)0x4cf0de;
  FUN_004052dc(aLStack_c + -4);
  local_24 = (undefined1 *)0x4cf0e6;
  FUN_004052dc(aLStack_c + -3);
  return;
}

