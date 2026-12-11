// rea decompile_all
// name: FUN_005c0240
// address: 0x5c0240
// body: available
// range: 0x5c0240-0x5c0638 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5c025f (push 0x5c0639 followed by fs-segment stack chaining); handler 0x5c0639 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005c0240(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined1 auStack_a [2];
  undefined4 local_8;
  
  local_1c = auStack_a + 6;
  iVar5 = 7;
  do {
    local_8 = 0;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_005c0639;
  local_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined1 *)0x5c0273;
  FUN_004055a4(param_4 + -4,*(undefined4 *)(param_4 + -8));
  if (*(int *)(param_4 + -0xc) < param_1) {
    param_1 = *(int *)(param_4 + -0xc) + 1;
  }
  iVar5 = *(int *)(param_4 + -0x10);
  *(undefined4 *)(param_4 + -0x10) = 0xffffffff;
  local_28 = (undefined1 *)0x5c02a0;
  iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -8));
  iVar3 = iVar3 + 2;
  local_28 = (undefined1 *)0x0;
  local_2c = auStack_a + -6;
  local_30 = (undefined1 *)0x5c02c9;
  FUN_004054c4(auStack_a + -10,*(undefined1 *)(param_4 + -0x11));
  puVar1 = local_2c;
  local_2c = (undefined1 *)0x5c02d7;
  iVar4 = FUN_0059766c(unaff_ESI,puVar1,1);
  if (iVar4 == 0) {
    for (; iVar5 < param_1; iVar5 = iVar5 + 1) {
      if (*(char *)(*(int *)(param_4 + -0x18) + iVar5) == ' ') {
        local_28 = (undefined1 *)0x5c0308;
        FUN_00405374(&local_8,&DAT_005c0668);
      }
      else {
        local_28 = (undefined1 *)0x5c031d;
        cVar2 = FUN_0059a5a4(*(undefined4 *)(param_4 + -0x18),iVar5,*(undefined4 *)(param_4 + -0x1c)
                            );
        if (cVar2 != '\0') {
          local_28 = (undefined1 *)0x5c0334;
          cVar2 = FUN_0059a5a4(*(undefined4 *)(param_4 + -0x18),iVar5,
                               *(undefined4 *)(param_4 + -0x20));
          if (cVar2 == '\0') {
            local_28 = (undefined1 *)0x5c0372;
            FUN_004054c4(&local_8,CONCAT31((int3)((uint)*(int *)(param_4 + -0x18) >> 8),
                                           *(undefined1 *)(*(int *)(param_4 + -0x18) + iVar5)));
            goto LAB_005c0372;
          }
        }
        local_28 = (undefined1 *)0x5c034f;
        FUN_0040d1bc(*(undefined1 *)(*(int *)(param_4 + -0x18) + iVar5),2,auStack_a + -0xe);
        local_28 = (undefined1 *)0x5c035f;
        FUN_004055e8(&local_8,&DAT_005c0674,unaff_EDI);
      }
LAB_005c0372:
      local_28 = (undefined1 *)0x5c037a;
      iVar4 = FUN_0040559c(local_8);
      if (0x4b < iVar4 + iVar3) {
        local_28 = *(undefined1 **)(param_4 + -4);
        local_2c = *(undefined1 **)(param_4 + -0x24);
        local_30 = &DAT_005c0680;
        local_34 = &DAT_005c068c;
        local_38 = *(undefined1 **)(param_4 + -8);
        local_3c = (undefined1 *)0x5c03ad;
        FUN_0040565c(param_4 + -4,5);
        local_28 = (undefined1 *)0x5c03b8;
        iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -8));
        iVar3 = iVar3 + 2;
      }
      local_28 = (undefined1 *)0x5c03cb;
      FUN_004055a4(param_4 + -4,local_8);
      local_28 = (undefined1 *)0x5c03d6;
      iVar4 = FUN_0040559c(local_8);
      iVar3 = iVar3 + iVar4;
    }
  }
  else if (iVar4 == 1) {
    for (; iVar5 < param_1; iVar5 = iVar5 + 3) {
      if (0x4b < iVar3 + 4) {
        local_28 = *(undefined1 **)(param_4 + -4);
        local_2c = *(undefined1 **)(param_4 + -0x24);
        local_30 = &DAT_005c0680;
        local_34 = &DAT_005c068c;
        local_38 = *(undefined1 **)(param_4 + -8);
        local_3c = (undefined1 *)0x5c0422;
        FUN_0040565c(param_4 + -4,5);
        local_28 = (undefined1 *)0x5c042d;
        iVar3 = FUN_0040559c(*(undefined4 *)(param_4 + -8));
        iVar3 = iVar3 + 2;
      }
      *(uint *)(param_4 + -0x28) = (uint)*(byte *)(*(int *)(param_4 + -0x18) + iVar5);
      if (param_1 - iVar5 == 1) {
        local_28 = *(undefined1 **)(param_4 + -4);
        local_2c = (undefined1 *)0x5c046e;
        FUN_004054c4(&local_1c,
                     CONCAT31((uint3)(*(uint *)(param_4 + -0x28) >> 10),
                              (&DAT_00781c14)[*(uint *)(param_4 + -0x28) >> 2]));
        local_2c = local_1c;
        local_30 = (undefined1 *)0x5c048b;
        FUN_004054c4(&local_20,(&DAT_00781c14)[(*(uint *)(param_4 + -0x28) & 3) * 0x10]);
        local_30 = local_20;
        local_34 = &DAT_005c0698;
        local_38 = (undefined1 *)0x5c04a3;
        FUN_0040565c(param_4 + -4,4);
      }
      else if (param_1 - iVar5 == 2) {
        *(uint *)(param_4 + -0x2c) = (uint)*(byte *)(*(int *)(param_4 + -0x18) + 1 + iVar5);
        local_28 = *(undefined1 **)(param_4 + -4);
        local_2c = (undefined1 *)0x5c04d6;
        FUN_004054c4(&local_24,
                     CONCAT31((uint3)(*(uint *)(param_4 + -0x28) >> 10),
                              (&DAT_00781c14)[*(uint *)(param_4 + -0x28) >> 2]));
        local_2c = local_24;
        iVar4 = (*(uint *)(param_4 + -0x28) & 3) * 0x10 + (*(uint *)(param_4 + -0x2c) >> 4);
        local_30 = (undefined1 *)0x5c04fe;
        FUN_004054c4(&local_28,CONCAT31((int3)((uint)iVar4 >> 8),(&DAT_00781c14)[iVar4]));
        local_30 = local_28;
        local_34 = (undefined1 *)0x5c051b;
        FUN_004054c4(&local_2c,(&DAT_00781c14)[(*(uint *)(param_4 + -0x2c) & 0xf) * 4]);
        local_34 = local_2c;
        local_38 = &DAT_005c0674;
        local_3c = (undefined1 *)0x5c0533;
        FUN_0040565c(param_4 + -4,5);
      }
      else {
        *(uint *)(param_4 + -0x2c) = (uint)*(byte *)(*(int *)(param_4 + -0x18) + 1 + iVar5);
        *(uint *)(param_4 + -0x30) = (uint)*(byte *)(*(int *)(param_4 + -0x18) + 2 + iVar5);
        local_28 = *(undefined1 **)(param_4 + -4);
        local_2c = (undefined1 *)0x5c0577;
        FUN_004054c4(&local_30,
                     CONCAT31((uint3)(*(uint *)(param_4 + -0x28) >> 10),
                              (&DAT_00781c14)[*(uint *)(param_4 + -0x28) >> 2]));
        local_2c = local_30;
        iVar4 = (*(uint *)(param_4 + -0x28) & 3) * 0x10 + (*(uint *)(param_4 + -0x2c) >> 4);
        local_30 = (undefined1 *)0x5c059f;
        FUN_004054c4(&local_34,CONCAT31((int3)((uint)iVar4 >> 8),(&DAT_00781c14)[iVar4]));
        local_30 = local_34;
        iVar4 = (*(uint *)(param_4 + -0x2c) & 0xf) * 4 + (*(uint *)(param_4 + -0x30) >> 6);
        local_34 = (undefined1 *)0x5c05c7;
        FUN_004054c4(&local_38,CONCAT31((int3)((uint)iVar4 >> 8),(&DAT_00781c14)[iVar4]));
        local_34 = local_38;
        local_38 = (undefined1 *)0x5c05e1;
        FUN_004054c4(&local_3c,(&DAT_00781c14)[*(uint *)(param_4 + -0x30) & 0x3f]);
        local_38 = local_3c;
        local_3c = (undefined1 *)0x5c05f4;
        FUN_0040565c(param_4 + -4,5);
      }
      iVar3 = iVar3 + 4;
    }
  }
  local_28 = (undefined1 *)0x5c0613;
  FUN_004055a4(param_4 + -4,*(undefined4 *)(param_4 + -0x24));
  puVar1 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_005c0640;
  local_20 = (undefined1 *)0x5c0630;
  FUN_00405300(&local_3c,0xb,puVar1);
  local_20 = (undefined1 *)0x5c0638;
  FUN_004052dc(&local_8);
  return;
}

