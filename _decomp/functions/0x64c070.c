// rea decompile_all
// name: FUN_0064c070
// address: 0x64c070
// body: available
// range: 0x64c070-0x64c1dc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64c08c (push 0x64c1dd followed by fs-segment stack chaining); handler 0x64c1dd lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064c070(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar7;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_34 = &LAB_0064c1dd;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  FUN_00652098(param_1);
  iVar3 = FUN_00429bc8();
  if (((0 < iVar3) && (*(int *)(*(int *)(param_1 + 0x1d8) + 4) != 0)) &&
     (*(int *)(*(int *)(*(int *)(param_1 + 0x1d8) + 4) + 0x30) != 0)) {
    FUN_00652098(param_1);
    iVar3 = FUN_00429bc8();
    if (-1 < iVar3 + -1) {
      iVar6 = 0;
      do {
        uVar4 = FUN_00652098(param_1);
        FUN_0064a60c(uVar4,iVar6);
        cVar2 = FUN_0064b168();
        if ((cVar2 == '\x01') || (cVar2 == '\x03')) {
          uVar4 = FUN_00652098(param_1);
          uVar4 = FUN_0064a60c(uVar4,iVar6);
          FUN_0064af7c(uVar4,&local_10);
          FUN_00405564(&local_c,local_10);
          iVar5 = FUN_006406f0(*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x1d8) + 4) + 0x30),
                               local_c);
          if (iVar5 != 0) {
            FUN_00405b74(&local_18,local_8);
            uVar4 = FUN_00652098(param_1);
            uVar4 = FUN_0064a60c(uVar4,iVar6);
            FUN_0064af7c(uVar4,&local_1c);
            FUN_00405c68(&local_14,3);
            FUN_00405564(&local_8,local_14);
          }
        }
        iVar6 = iVar6 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    puVar7 = &local_20;
    iVar3 = FUN_0040559c(local_8);
    FUN_004057fc(local_8,1,iVar3 + -1,puVar7);
    FUN_00651fbc(param_1,local_20);
    FUN_0064d5e0(param_1);
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0064c1e4;
  puStack_34 = (undefined1 *)0x64c1c2;
  FUN_004052dc(&local_20,uStack_38,puVar1);
  puStack_34 = (undefined1 *)0x64c1cf;
  FUN_00405a00(&local_1c,4);
  puStack_34 = (undefined1 *)0x64c1dc;
  FUN_00405300(&local_c,2);
  return;
}

