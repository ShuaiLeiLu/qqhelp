// rea decompile_all
// name: FUN_005ec070
// address: 0x5ec070
// body: available
// range: 0x5ec070-0x5ec0ad inclusive
// range: 0x5ec0ce-0x5ec0e7 inclusive
// range: 0x5ec108-0x5ec213 inclusive
// range: 0x5ec234-0x5ec32e inclusive
// range: 0x5ec34f-0x5ec46d inclusive
// range: 0x5ec48e-0x5ec5e6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ec091 (push 0x5ec5e7 followed by fs-segment stack chaining); handler 0x5ec5e7 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005ec070(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  int extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  int extraout_EDX_02;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined8 local_2c;
  undefined4 local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 6;
  do {
    local_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_005ec5e7;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = (double)CONCAT44(0x5ec09b,(uint)local_2c);
  uVar3 = FUN_005e9ee8(param_1);
  switch(uVar3 & 0x7f) {
  default:
    break;
  case 1:
    local_2c = (double)CONCAT44(0x5ec0d5,(uint)local_2c);
    uVar3 = FUN_005e5b5c(param_2);
    switch(uVar3 & 0x7f) {
    default:
      break;
    case 1:
      local_2c = (double)CONCAT44(0x5ec10f,(uint)local_2c);
      uVar3 = (**(code **)(*param_2 + 0x7c))();
      local_2c = (double)(longlong)(int)((uint)*(byte *)(param_1 + 4) - (uVar3 & 0x7f));
      local_30 = 0x5ec123;
      FUN_005ec00c();
      break;
    case 2:
      local_2c = (double)CONCAT44(0x5ec134,(uint)local_2c);
      (**(code **)(*param_2 + 0x84))();
      local_8 = (int)(char)param_1[4];
      local_2c = (double)((float10)local_8 - in_ST0);
      local_30 = 0x5ec14e;
      FUN_005ec03c();
      break;
    case 3:
      local_2c = (double)CONCAT44(0x5ec15f,(uint)local_2c);
      (**(code **)(*param_2 + 0x88))();
      local_8 = (int)(char)param_1[4];
      local_2c = (double)(((float10)local_8 * (float10)_DAT_005ec5f8 - in_ST0) /
                         (float10)_DAT_005ec5f8);
      local_30 = 0x5ec185;
      FUN_005ec03c();
      break;
    case 4:
      local_2c._0_4_ = (uint)(char)param_1[4];
      local_2c._4_4_ = (int)(uint)local_2c >> 0x1f;
      local_30 = 0x5ec19f;
      uVar3 = (**(code **)(*param_2 + 0x80))();
      local_2c = (double)CONCAT44((local_2c._4_4_ - extraout_EDX) - (uint)((uint)local_2c < uVar3),
                                  (uint)local_2c - uVar3);
      local_30 = 0x5ec1af;
      FUN_005ec00c();
      break;
    case 7:
      local_2c = (double)CONCAT44(0x5ec1c3,(uint)local_2c);
      (**(code **)(*param_2 + 0x8c))(param_2,&local_c);
      local_2c = (double)CONCAT44(0x5ec1cb,(uint)local_2c);
      local_2c._4_4_ = FUN_00405b84(local_c);
      local_2c._0_4_ = 0x5ec1d6;
      (**(code **)(*param_1 + 0x3c))(param_1,&local_10);
      local_2c._0_4_ = 0x5ec1de;
      uVar5 = FUN_00405b84(local_10);
      uVar4 = local_2c._4_4_;
      local_2c = (double)CONCAT44(0x5ec1e4,(uint)local_2c);
      iVar6 = FUN_005e5968(uVar5,uVar4);
      local_2c = (double)(longlong)iVar6;
      local_30 = 0x5ec1ec;
      FUN_005ec00c();
    }
    break;
  case 2:
    local_2c = (double)CONCAT44(0x5ec201,(uint)local_2c);
    uVar3 = FUN_005e5b5c(param_2);
    switch(uVar3 & 0x7f) {
    default:
      break;
    case 1:
      local_2c = (double)CONCAT44(0x5ec23b,(uint)local_2c);
      cVar2 = (**(code **)(*param_2 + 0x7c))();
      local_8 = (int)cVar2;
      local_2c = *(double *)(param_1 + 4) - (double)local_8;
      local_30 = 0x5ec253;
      FUN_005ec03c();
      break;
    case 2:
      local_2c = (double)CONCAT44(0x5ec264,(uint)local_2c);
      (**(code **)(*param_2 + 0x84))();
      local_2c = (double)((float10)*(double *)(param_1 + 4) - in_ST0);
      local_30 = 0x5ec273;
      FUN_005ec03c();
      break;
    case 3:
      local_2c = (double)CONCAT44(0x5ec284,(uint)local_2c);
      (**(code **)(*param_2 + 0x88))();
      local_2c = (double)(((float10)*(double *)(param_1 + 4) * (float10)_DAT_005ec5f8 - in_ST0) /
                         (float10)_DAT_005ec5f8);
      local_30 = 0x5ec2a1;
      FUN_005ec03c();
      break;
    case 4:
      local_2c = (double)CONCAT44(0x5ec2b2,(uint)local_2c);
      uVar4 = (**(code **)(*param_2 + 0x80))();
      local_2c = *(double *)(param_1 + 4) - (double)CONCAT44(extraout_EDX_00,uVar4);
      local_30 = 0x5ec2ca;
      FUN_005ec03c();
      break;
    case 7:
      local_2c = (double)CONCAT44(0x5ec2de,(uint)local_2c);
      (**(code **)(*param_2 + 0x8c))(param_2,&local_1c);
      local_2c = (double)CONCAT44(0x5ec2e6,(uint)local_2c);
      local_2c._4_4_ = FUN_00405b84(local_1c);
      local_2c._0_4_ = 0x5ec2f1;
      (**(code **)(*param_1 + 0x3c))(param_1,&local_20);
      local_2c._0_4_ = 0x5ec2f9;
      uVar5 = FUN_00405b84(local_20);
      uVar4 = local_2c._4_4_;
      local_2c = (double)CONCAT44(0x5ec2ff,(uint)local_2c);
      iVar6 = FUN_005e5968(uVar5,uVar4);
      local_2c = (double)(longlong)iVar6;
      local_30 = 0x5ec307;
      FUN_005ec00c();
    }
    break;
  case 3:
    local_2c = (double)CONCAT44(0x5ec31c,(uint)local_2c);
    uVar3 = FUN_005e5b5c(param_2);
    switch(uVar3 & 0x7f) {
    default:
      break;
    case 1:
      local_2c = (double)CONCAT44(0x5ec356,(uint)local_2c);
      cVar2 = (**(code **)(*param_2 + 0x7c))();
      local_8 = (int)cVar2;
      local_2c = (double)(((float)*(longlong *)(param_1 + 4) - (float)local_8 * _DAT_005ec5f8) /
                         _DAT_005ec5f8);
      local_30 = 0x5ec37c;
      FUN_005ec03c();
      break;
    case 2:
      local_2c = (double)CONCAT44(0x5ec38d,(uint)local_2c);
      (**(code **)(*param_2 + 0x84))();
      local_2c = (double)(((float10)*(longlong *)(param_1 + 4) - in_ST0 * (float10)_DAT_005ec5f8) /
                         (float10)_DAT_005ec5f8);
      local_30 = 0x5ec3aa;
      FUN_005ec03c();
      break;
    case 3:
      local_2c = (double)CONCAT44(0x5ec3bb,(uint)local_2c);
      (**(code **)(*param_2 + 0x88))();
      local_2c = (double)(((float10)*(longlong *)(param_1 + 4) - in_ST0) / (float10)_DAT_005ec5f8);
      local_30 = 0x5ec3d2;
      FUN_005ec03c();
      break;
    case 4:
      local_2c = (double)CONCAT44(0x5ec3e3,(uint)local_2c);
      uVar4 = (**(code **)(*param_2 + 0x80))();
      local_2c = (double)(((float)*(longlong *)(param_1 + 4) -
                          (float)CONCAT44(extraout_EDX_01,uVar4) * _DAT_005ec5f8) / _DAT_005ec5f8);
      local_30 = 0x5ec409;
      FUN_005ec03c();
      break;
    case 7:
      local_2c = (double)CONCAT44(0x5ec41d,(uint)local_2c);
      (**(code **)(*param_2 + 0x8c))(param_2,&local_24);
      local_2c = (double)CONCAT44(0x5ec425,(uint)local_2c);
      local_2c._4_4_ = FUN_00405b84(local_24);
      local_2c._0_4_ = 0x5ec430;
      (**(code **)(*param_1 + 0x3c))(param_1,(int)&local_2c + 4);
      local_2c._0_4_ = 0x5ec438;
      uVar5 = FUN_00405b84(local_2c._4_4_);
      uVar4 = local_2c._4_4_;
      local_2c = (double)CONCAT44(0x5ec43e,(uint)local_2c);
      iVar6 = FUN_005e5968(uVar5,uVar4);
      local_2c = (double)(longlong)iVar6;
      local_30 = 0x5ec446;
      FUN_005ec00c();
    }
    break;
  case 4:
    local_2c = (double)CONCAT44(0x5ec45b,(uint)local_2c);
    uVar3 = FUN_005e5b5c(param_2);
    switch(uVar3 & 0x7f) {
    default:
      break;
    case 1:
      local_2c._0_4_ = param_1[4];
      local_2c._4_4_ = param_1[5];
      local_30 = 0x5ec49d;
      cVar2 = (**(code **)(*param_2 + 0x7c))();
      uVar3 = (uint)cVar2;
      local_2c = (double)CONCAT44((local_2c._4_4_ - ((int)uVar3 >> 0x1f)) -
                                  (uint)((uint)local_2c < uVar3),(uint)local_2c - uVar3);
      local_30 = 0x5ec4b1;
      FUN_005ec00c();
      break;
    case 2:
      local_2c = (double)CONCAT44(0x5ec4c2,(uint)local_2c);
      (**(code **)(*param_2 + 0x84))();
      local_2c = (double)((float10)*(longlong *)(param_1 + 4) - in_ST0);
      local_30 = 0x5ec4d3;
      FUN_005ec03c();
      break;
    case 3:
      local_2c = (double)CONCAT44(0x5ec4e4,(uint)local_2c);
      (**(code **)(*param_2 + 0x88))();
      local_2c = (double)(((float10)*(longlong *)(param_1 + 4) * (float10)_DAT_005ec5f8 - in_ST0) /
                         (float10)_DAT_005ec5f8);
      local_30 = 0x5ec501;
      FUN_005ec03c();
      break;
    case 4:
      local_2c._0_4_ = param_1[4];
      local_2c._4_4_ = param_1[5];
      local_30 = 0x5ec51a;
      uVar3 = (**(code **)(*param_2 + 0x80))();
      local_2c = (double)CONCAT44((local_2c._4_4_ - extraout_EDX_02) -
                                  (uint)((uint)local_2c < uVar3),(uint)local_2c - uVar3);
      local_30 = 0x5ec52a;
      FUN_005ec00c();
      break;
    case 7:
      local_2c = (double)CONCAT44(0x5ec53e,(uint)local_2c);
      (**(code **)(*param_2 + 0x8c))(param_2,&local_2c);
      local_2c = (double)CONCAT44(0x5ec546,(uint)local_2c);
      local_2c._4_4_ = FUN_00405b84((uint)local_2c);
      local_2c._0_4_ = 0x5ec551;
      (**(code **)(*param_1 + 0x3c))(param_1,&local_30);
      local_2c._0_4_ = 0x5ec559;
      uVar5 = FUN_00405b84(local_30);
      uVar4 = local_2c._4_4_;
      local_2c = (double)CONCAT44(0x5ec55f,(uint)local_2c);
      iVar6 = FUN_005e5968(uVar5,uVar4);
      local_2c = (double)(longlong)iVar6;
      local_30 = 0x5ec567;
      FUN_005ec00c();
    }
    break;
  case 7:
    local_2c = (double)CONCAT44(0x5ec576,(uint)local_2c);
    cVar2 = FUN_005e5b5c(param_2);
    if (((byte)(cVar2 - 1U) < 4) || ((byte)(cVar2 - 1U) == 6)) {
      local_2c = (double)CONCAT44(0x5ec58c,(uint)local_2c);
      (**(code **)(*param_2 + 0x8c))(param_2,&local_34);
      local_2c = (double)CONCAT44(0x5ec594,(uint)local_2c);
      local_2c._4_4_ = FUN_00405b84(local_34);
      local_2c._0_4_ = 0x5ec59f;
      (**(code **)(*param_1 + 0x3c))(param_1,&local_38);
      local_2c._0_4_ = 0x5ec5a7;
      uVar5 = FUN_00405b84(local_38);
      uVar4 = local_2c._4_4_;
      local_2c = (double)CONCAT44(0x5ec5ad,(uint)local_2c);
      iVar6 = FUN_005e5968(uVar5,uVar4);
      local_2c = (double)(longlong)iVar6;
      local_30 = 0x5ec5b5;
      FUN_005ec00c();
    }
  }
  puVar1 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_005ec5ee;
  local_20 = (undefined1 *)0x5ec5d9;
  FUN_00405a00(&local_38,8,puVar1);
  local_20 = (undefined1 *)0x5ec5e6;
  FUN_00405a00(&local_10,2);
  return;
}

