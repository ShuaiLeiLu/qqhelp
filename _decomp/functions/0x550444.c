// rea decompile_all
// name: FUN_00550444
// address: 0x550444
// body: available
// range: 0x550444-0x55058c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x55046d (push 0x55058d followed by fs-segment stack chaining); handler 0x55058d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00550444(int *param_1,undefined4 *param_2,int param_3,int param_4)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  undefined4 *in_FS_OFFSET;
  byte bVar9;
  int aiStackY_1804 [1514];
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28 [4];
  undefined4 local_18;
  int local_14 [4];
  
  bVar9 = 0;
  local_30 = 0;
  local_2c = 0;
  local_18 = *param_2;
  local_14[0] = param_2[1];
  local_14[1] = param_2[2];
  local_14[2] = param_2[3];
  puStack_40 = (undefined1 *)(local_14 + 4);
  puStack_44 = &LAB_0055058d;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  if (param_3 == 0) {
    if (param_4 == 0) goto LAB_00550572;
    local_14[3] = FUN_0043667c(PTR_PTR_00434624,1);
    FUN_00436f50(local_14[3],param_4);
  }
  else {
    local_14[3] = param_3;
  }
  local_28[0] = local_18;
  local_14[(uint)bVar9 * -2 + -4] = local_14[(uint)bVar9 * -2];
  local_14[(uint)bVar9 * -2 + (uint)bVar9 * -2 + -3] =
       local_14[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
  (local_14 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + -3)[(uint)bVar9 * -2 + 1] =
       (local_14 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
  (**(code **)(**(int **)(local_14[3] + 0xc) + 8))(*(int **)(local_14[3] + 0xc),param_1[0x1a]);
  uVar2 = FUN_0051cb74(param_1,(char)param_1[0x88]);
  uVar8 = uVar2 | 0x10;
  uVar2 = uVar2 | 0x410;
  FUN_0045a1b0(param_1,&local_2c);
  uVar6 = local_2c;
  uVar3 = FUN_00436ed0(local_14[3]);
  FUN_00510dcc(uVar3,uVar6,local_28,uVar2);
  iVar4 = FUN_0055aa68(&local_18,0);
  iVar5 = FUN_0055aa68(local_28,1);
  iVar7 = iVar4 - iVar5 >> 1;
  if (iVar7 < 0) {
    iVar7 = iVar7 + (uint)((iVar4 - iVar5 & 1U) != 0);
  }
  local_14[0] = iVar7 + local_14[0] + param_1[0x86];
  local_14[2] = FUN_0055aa68(local_28,CONCAT31((int3)((uint)local_14[0] >> 8),1));
  local_14[2] = local_14[2] + local_14[0];
  puVar12 = &local_18;
  iVar4 = param_1[0x8a];
  uVar11 = 0;
  uVar10 = 0;
  uVar6 = (**(code **)(*param_1 + 0x50))();
  FUN_0045a1b0(param_1,&local_30);
  uVar3 = FUN_0040579c(local_30);
  FUN_00511c04(local_14[3],uVar3,uVar6,uVar10,uVar11,iVar4,uVar8,puVar12);
  if ((param_3 == 0) && (local_14[3] != 0)) {
    FUN_00414340(local_14 + 3);
  }
LAB_00550572:
  puVar1 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_00550594;
  puStack_44 = (undefined1 *)0x55058c;
  FUN_00405300(&local_30,2,puVar1);
  return;
}

