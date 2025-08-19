// Copyright (c) 2010 Satoshi Nakamoto
// Copyright (c) 2009-2014 The Bitcoin Core developers
// Copyright (c) 2018-2023 Zen Blockchain Foundation
// Copyright (c) 2023-2024 The Horizen Foundation
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include "main.h"
#include "crypto/equihash.h"

#include "util.h"
#include "utilstrencodings.h"

#include <assert.h>

#include <boost/assign/list_of.hpp>

#include "base58.h"

using namespace std;

#include "chainparamsseeds.h"

/**
 * Main network
 */
/**
 * What makes a good checkpoint block?
 * + Is surrounded by blocks with reasonable timestamps
 *   (no blocks before with a timestamp after, none after with
 *    timestamp before)
 * + Contains no strange transactions
 */

const arith_uint256 maxUint = UintToArith256(uint256S("ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"));

class CMainParams : public CChainParams {
public:
    CMainParams() {
        strNetworkID = "main";
        strCurrencyUnits = "VIB";
        consensus.nSubsidySlowStartInterval = 2;
        consensus.nSubsidyHalvingInterval = 840000;
        consensus.nMajorityEnforceBlockUpgrade = 750;
        consensus.nMajorityRejectBlockOutdated = 950;
        consensus.nMajorityWindow = 4000;
        consensus.powLimit = uint256S("0007ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
        consensus.nPowAveragingWindow = 17;
        assert(maxUint/UintToArith256(consensus.powLimit) >= consensus.nPowAveragingWindow);
        consensus.nPowMaxAdjustDown = 32; // 32% adjustment down
        consensus.nPowMaxAdjustUp = 16; // 16% adjustment up
        consensus.nPowTargetSpacing = 2.5 * 60;
//        consensus.fPowAllowMinDifficultyBlocks = false;

        /**
         * ZEN Network Magic Start Value
         */
        pchMessageStart[0] = 0x29;
        pchMessageStart[1] = 0x96;
        pchMessageStart[2] = 0x49;
        pchMessageStart[3] = 0xd2;
        nDefaultPort = 2147;
//       nMinerThreads = 0;
        nMaxTipAge = 24 * 60 * 60;
        nPruneAfterHeight = 100000;
        const size_t N = 200, K = 9;
        BOOST_STATIC_ASSERT(equihash_parameters_acceptable(N, K));
        nEquihashN = N;
        nEquihashK = K;

        /**
         * Build the genesis block. Note that the output of its generation
         * transaction cannot be spent since it did not originally exist in the
         * database (and is in any case of zero value).
         *
         * >>> from pyblake2 import blake2s
         * >>> 'Zcash' + blake2s(b'The Economist 2016-10-29 Known unknown: Another crypto-currency is born. BTC#436254 0000000000000000044f321997f336d2908cf8c8d6893e88dbf067e2d949487d ETH#2521903 483039a6b6bd8bd05f0584f9a078d075e454925eb71c1f13eaff59b405a721bb DJIA close on 27 Oct 2016: 18,169.68').hexdigest()
         */
        const char* pszTimestamp = "18/Aug/2025 Vibit Genesis: decentralization takes root";
        CMutableTransaction txNew;
        txNew.nVersion = 1;
        txNew.vin.resize(1);
        txNew.vin[0].scriptSig = CScript() << 486604799 << CScriptNum(4) << vector<unsigned char>(reinterpret_cast<const unsigned char*>(pszTimestamp), reinterpret_cast<const unsigned char*>(pszTimestamp) + strlen(pszTimestamp));
        txNew.addOut(CTxOut());
        txNew.getOut(0).nValue = 0;
        txNew.getOut(0).scriptPubKey = CScript() << ParseHex("04678afdb0fe5548271967f1a67130b7105cd6a828e03909a67962e0ea1f61deb649f6bc3f4cef38c4f35504e51ec112de5c384df7ba0b8d578a4c702b6bf11d5f") << OP_CHECKSIG;
        genesis.vtx.push_back(txNew);
        genesis.hashPrevBlock.SetNull();
        genesis.hashMerkleRoot = genesis.BuildMerkleTree();
        genesis.nVersion = 4;
        genesis.nTime    = 1755514541;
        genesis.nBits    = 0x1f07ffff;
        genesis.nNonce   = uint256S("0x000000000000000000000000000000000000000000000000000000000000039d");
        genesis.nSolution = ParseHex("000ea1e7ef4e2545048d9589cbc2b82f167a5908aa26b4ad9cc59dc8d4ff729645cd47ddd359f8bad1e30551dbf16ed6217d5ddf109ae04b318139d82d738a2d7117df6dda2d594d4abb28a3677aff43fabb9f9b01329f1c998a4a1e92dd22ba496c79cce2e63720c53128aed1f1e83b5fed6ed3e759ceb5df76ae5db24d0447d3015631b5099aaca2cfa6562e52ae60f779333a0486ed2ed5a745f5d8e407977d1742afe15cbe3601a2a9bf89828d7278bc405e3f30a2693ede5d243c26e312d6c3ce3c43853e04d8b1c3b09d667d5c8c9b03370b08de8787fc963162690eb2e9d9ee09feb7d1050aa6b526c394535fb51115e82522160e331c232816b06a6672675073f925e26bd09af8b95efa2d902d2331e6b25aa0a9eddd7cc25c167d7e4948c0eca7422061fcc21f9bcde7520453916a48952119687b146c289ea22c149bd771349b82a4ef252ec996bd3067cf0186fac6d8f9034fd3e3c1a05a7dd3a4d7263dcafb0b130dfeebd2940dee5574648dbfe1ea2a2dd2135a105684a254452f10e95ca33d2266aa9d2f537f2e9a233b771b468f6848f03e65269ad436faa597ddd911256b89c10d8bbe99397b74be6e3095e136290c9910660fe4fa2b6b8f7bf1c2b68f93f4484241c2f87ba225eb428e25e77ad5539ab870027155ff7c57de1c4f3ad67f091def12a7912c863c91bc930e518b533eaa01a8aaaa07441322317dc1252766196ca02c4a79f302700e16dee0012ddbff933924aeab95324f528b880e4f6d8ddb05063d1f3990f4a02a04d147b39f206421ab19ab759694994727932c13262d457bd1152eed01bbfe529212c551653462dcd11e1f661edf9ad70317f0bab890d06ea08c05e52068e6fe659d4cbfef881569bbedc545c9faa505f6abd1c5149b67badf603d16054ad31a1cfb6f3d6dd42e76283d5eab715f2290003bc39f505157aab907439a4bbc3cddc05dbb96f21854fe76f8cf8f8f92d024256055a26a6d15f78c8f0449026bf2d5f074ef7dd232314f8784d16d88a1bc26961cbe769a85db7c4b43f0f03b7cc5a276d1b15e04f483e3438ecd7ced7941c5009cc73d6354ab8ad41c6039b0aaef9eadcbc8c679de7a4d4f1ca75d3a6d157b02b04e6afa255a2b62c4865ead04cb2317d2d963a73461efdd34bdd6218d96267e5db37839dc5e2e0364329e52d03b1f2927e1a8511c33ce2f609a240405a92915bd08d40abd1b737f691c7368e21c702c1f164e4ecce25deeab7e7f831e7bb525f4fc4c360c171772b5488d945ed7f73cb37997689e0734d6bcd9ef066be4105a0c43228c8a00fd573f259cab867936152da8b22f314f2029dccb848ef5f4f9d231589adee81821c79f4fcaaacccea692cfdac8df890f67c953bc1faa1a13ae93eda52f3a46513d60580753fa5d540a010e288fc3168d8ec5e8e1429f62a21f36fcbd2f6f0831e425affb2233f71f436721bbd03152475f989e101a4ce04588a7aabfa73114d5b9d2e05f02190eb124dbfe5536f07f6db83b326c59ff8bc7b66e3f28f6040b6de9edc71e4e6d05610db7e2505505006cb60a0f1d7290424d5fcf9d92648a03aef00d815e7c2b78047e91f02d6c1781a21bf08d8975b5b571647b61b3174859e096160f4f92aba3ef14e97ae91e1e9a59ec073798874ca69f936baf37c3a74f0ac6670c37b8b53e533b0208175a5aca41650ac6557d2edf5c1df29c13838daaf989c150df60b2762c77e3a75e03de1bf214fcce4845cf433d2f0735d10bba01517752184e9808833b86188c8fc7319379b47cf582bf3ac1dc276508b46dd83631ed4fe09092ce8a1c75c7d0bbdf903b0cd95e5e3524b12dd9763463c84b349598209e545d27ae6ec04250d4035e99a62ab1e20fdf7e431d4937");

        consensus.hashGenesisBlock = genesis.GetHash();
        assert(consensus.hashGenesisBlock == uint256S("0x000725544e7bfe8a535943c099bdbefc862886c6ac5d70e086c03d7fd310204f"));
        assert(genesis.hashMerkleRoot == uint256S("0x13de8d051ca232559a39c4e2a43ae843fb9a1a948ba9370df43cb0ac4403ca7b"));

        vFixedSeeds.clear();
        vSeeds.clear();

        // guarantees the first 2 characters, when base58 encoded, are "vn"
        // guarantees the first 2 characters, when base58 encoded, are "v1"
        base58Prefixes[PUBKEY_ADDRESS]     = {0x1E, 0x48}; 
        base58Prefixes[PUBKEY_ADDRESS_OLD] = {0x1D, 0xD8}; 
        // guarantees the first 2 characters, when base58 encoded, are "zs"
        // guarantees the first 2 characters, when base58 encoded, are "t3"
        base58Prefixes[SCRIPT_ADDRESS]     = {0x20,0x96};
        base58Prefixes[SCRIPT_ADDRESS_OLD]     = {0x1C,0xBD};
        // the first character, when base58 encoded, is "5" or "K" or "L" (as in Bitcoin)
        base58Prefixes[SECRET_KEY]         = {0x80};
        // do not rely on these BIP32 prefixes; they are not specified and may change
        base58Prefixes[EXT_PUBLIC_KEY]     = {0x04,0x88,0xB2,0x1E};
        base58Prefixes[EXT_SECRET_KEY]     = {0x04,0x88,0xAD,0xE4};
        // guarantees the first 2 characters, when base58 encoded, are "zc"
        base58Prefixes[ZCPAYMENT_ADDRRESS] = {0x16,0x9A};
        // guarantees the first 2 characters, when base58 encoded, are "SK"
        base58Prefixes[ZCSPENDING_KEY]     = {0xAB,0x36};

        vFixedSeeds = std::vector<SeedSpec6>(pnSeed6_main, pnSeed6_main + ARRAYLEN(pnSeed6_main));

        fMiningRequiresPeers = true;
        fDefaultConsistencyChecks = false;
        fRequireStandard = true;
        fMineBlocksOnDemand = false;
        fTestnetToBeDeprecatedFieldRPC = false;

        nCbhMinimumAge = 99;
        nCbhSafeDepth = 52596;
        nScCoinsMaturity = 10;
        nScNumBlocksForScFeeCheck = 200;
        nScMinWithdrawalEpochLength = 100;
        nScMaxWithdrawalEpochLength = 4032; // one week at 1 block/2.5 min rate
        nScMaxNumberOfCswInputsInMempool = 100;

        checkpointData = (Checkpoints::CCheckpointData) {
            boost::assign::map_list_of
            (       0, consensus.hashGenesisBlock)
        };
    }
};
static CMainParams mainParams;

/**
 * Testnet (v3)
 */
class CTestNetParams : public CMainParams {
public:
    CTestNetParams() {
        strNetworkID = "test";
        strCurrencyUnits = "VIT";
        consensus.nMajorityEnforceBlockUpgrade = 51;
        consensus.nMajorityRejectBlockOutdated = 75;
        consensus.nMajorityWindow = 400;
        consensus.powLimit = uint256S("07ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
        assert(maxUint/UintToArith256(consensus.powLimit) >= consensus.nPowAveragingWindow);
//        consensus.fPowAllowMinDifficultyBlocks = true;

        pchMessageStart[0] = 0xbf;
        pchMessageStart[1] = 0xf2;
        pchMessageStart[2] = 0xcd;
        pchMessageStart[3] = 0xe6;
        nDefaultPort = 19033;
//        nMinerThreads = 0;
        nPruneAfterHeight = 1000;

        genesis.nTime = 1755514541;
        genesis.nBits = 0x2007ffff;
        genesis.nNonce = uint256S("0x0000000000000000000000000000000000000000000000000000000000000001");
        genesis.nSolution = ParseHex("0011d7d263db272b77f4f7354ec663a235e29218c8258c44ad4d23997fd390f264e0c895293be87803660b07de643994819da5a59641503c0392865478b3f413f015aba238ffbdd0fa2378184b3a8d80c53b9b2703e761c8d657f5dd12a5e220f056d1bc992a9191d5044d5d50714a20410a3a613f0c31a2ab23823f489e07173313fd0eeaabd10346fb237ab6fe01e31151f61df6154da45f0d9152ee52798f1e73e64c07daae2e0704956edd87c9b8ff64b1a166b243fd3fe84e164019af0d4a41890dc4bb8c23018af2acfcec4ef039b81032288e939a8a2b07ec932e2e21eec63235d3d8cb3eb23c63299f1595d56527da41cb4716441379155314adec49a7525d31b1f0f71b3abb49d9f20bd5ab271f1eff9720d03f914fe5d37721ad2cc64efc5cfcac43118d1f7d9e3c0f89aaf4707cf93faf1aefbe5ba8474b05522517d56ae0a7ebbbc4ea71c355995f9632038988bc9309dc64b084e360a6a5bad2d6d85a3c9327ee5748f0ce7eb91bd4836c2ff940c68ae416472d1390a6e818ebb2b595fdc55f722fd4169b9f1b4aa815bf9bb36732676dd07266e6b5b9a8ddc4d67e26f805d405a4312eb419974101b1096e82bc6f5d15754c222f114b89afa995fe1d49f81dda6cdfa15bbee33c1022b9afb08778367946d14568b033fc53a74f9b321056e9c95a127923406a625411f6f94e155adc10510658f73974b73805d6f9764a29630415b056567b0b1389eb1d9c46df98ed55b36eb629315d79ab5c91b90b318f5c1e94d38fe064a504077e45ae9b40fe436e0ee93193240bb7d7ccc7b6919a6022be15031705d80ea13cdb5f2c9c43e6e9a71b8651029bda4b7fbb461e8d5a0e0971b03bfcdec2dce3aaf34cbc1d1c983f10f929ce1393bb8df5e1e3a9e3dcf0614d5811f77f1af5565ed0534a73a0b4b7de0956fa7ef19fbc436d00f695c406126451895f92a7523cb78da8de3dd2686d6e9f75b8e7d9495ad52993b4ce386286c59e83a11e96ae34674a14589887dc7321f9248b48c3bb998b2d322b96a3d0419caad9a2ea7a9cb760bf73b52bb8037c8aabe85d236523d83517fd2bc8eb9b041d63021f6bc34810670691f8d788b52fed9e1640b25c77500fe28a85c99b39bfd45ed3bd14aed94142b8f6dc3b130a68b65f286d0fdb9af4b510c02a526adf165ba6093eac86c88b38f07f4c630e48c5e749acf4b00b7821b361a021d86b6dfa17823b3c444530ff17e949e6363f05aef88e59268e5db4dd07c0fb35c72718bad13aee8a01a838ea8bd1dde705a264a47a0c1ff918ac12545222ea52908e9f8af6b4d65cadb20d635a395d199b44fc45e59ea9357e837ad073aab6b8f51ebdfc1368913ebf850b7b765581adfae9241a3783ffeb3016e1890830cfb07506cf517f179b98e8fb198e559b0ad49c422f6ca16f9ffe442162e89fb2976f5662d31990b2fd538e38d11b96a266b6d8bf398a7fbc40ac0d59c3897f93251911a3122cf97345a58dd970061f16b0b2996e152fc93cc89357a162c309f48a1873be0b434f7760890be3925042b34226d6964ec2342dad1616f29ad752235d6181435772a0e0012cf0f5cc8c14fef42dd90a391c5723d1683e2d800879f67ba02a1f39362e8f927590d660d296bcd136931df13f1d67146697ce6cec5171e1165446f543b045c5c52e4a0e34c1dfac0d1918bd3986c6ee3ad6ea7f8f28fdf4cf2745acc7264f1028fe3b1647d364908a2177f140722937ccca8791e6a6ee1a84e70b40b07da0049da4e7146b3a79ca795da3f24164dcfeadfd26bc4bfc9c3c2ca689dcdacc433e6c69d4665bab8871376d8d0b7d1b588784b356abc156e5526b82f5ff75197d1bb98c31c18b42b31eacfbc128552924fe971957816bb711");
        consensus.hashGenesisBlock = genesis.GetHash();
        assert(consensus.hashGenesisBlock == uint256S("0x04d3aa065e57a436ee3dfe63c110ad8b6add31520180395cbdafc35ec3d6f9d9"));

        vFixedSeeds.clear();
        vSeeds.clear();
        vSeeds.push_back(CDNSSeedData("dnsseed.testnet.horizen.global", "dnsseed.testnet.horizen.global")); // dns seeder
        vSeeds.push_back(CDNSSeedData("dnsseed.testnet.zensystem.io", "dnsseed.testnet.zensystem.io")); // dns seeder
        vSeeds.push_back(CDNSSeedData("testnet.horizen.global", "testnet.horizen.global")); // fixed seed
        vSeeds.push_back(CDNSSeedData("testnet.zensystem.io", "testnet.zensystem.io")); // fixed seed
        vSeeds.push_back(CDNSSeedData("node1.zenchain.info", "node1.zenchain.info")); // fixed seed

        // guarantees the first 2 characters, when base58 encoded, are "zt"
        // guarantees the first 2 characters, when base58 encoded, are "tm"
        base58Prefixes[PUBKEY_ADDRESS]     = {0x20,0x98};
        base58Prefixes[PUBKEY_ADDRESS_OLD]     = {0x1D,0x25};
        // guarantees the first 2 characters, when base58 encoded, are "zr"
        // guarantees the first 2 characters, when base58 encoded, are "t2"
        base58Prefixes[SCRIPT_ADDRESS]     = {0x20,0x92};
        base58Prefixes[SCRIPT_ADDRESS_OLD]     = {0x1C,0xBA};
        // the first character, when base58 encoded, is "9" or "c" (as in Bitcoin)
        base58Prefixes[SECRET_KEY]         = {0xEF};
        // do not rely on these BIP32 prefixes; they are not specified and may change
        base58Prefixes[EXT_PUBLIC_KEY]     = {0x04,0x35,0x87,0xCF};
        base58Prefixes[EXT_SECRET_KEY]     = {0x04,0x35,0x83,0x94};
        // guarantees the first 2 characters, when base58 encoded, are "zt"
        base58Prefixes[ZCPAYMENT_ADDRRESS] = {0x16,0xB6};
        // guarantees the first 4 characters, when base58 encoded, are "ZiVt"
        base58Prefixes[ZCVIEWING_KEY]      = {0xA8,0xAC,0x0C};
        // guarantees the first 2 characters, when base58 encoded, are "ST"
        base58Prefixes[ZCSPENDING_KEY]     = {0xAC,0x08};

        vFixedSeeds = std::vector<SeedSpec6>(pnSeed6_test, pnSeed6_test + ARRAYLEN(pnSeed6_test));

        fMiningRequiresPeers = true;
        fDefaultConsistencyChecks = false;
        fRequireStandard = true;
        fMineBlocksOnDemand = false;
        fTestnetToBeDeprecatedFieldRPC = true;

        nCbhMinimumAge = 99;
        nCbhSafeDepth = 52596;
        nScCoinsMaturity = 10;
        nScNumBlocksForScFeeCheck = 200;
        nScMinWithdrawalEpochLength = 100;
        nScMaxWithdrawalEpochLength = 4032;
        nScMaxNumberOfCswInputsInMempool = 100;

        checkpointData = (Checkpoints::CCheckpointData) {
            boost::assign::map_list_of
            (       0, consensus.hashGenesisBlock)
            (   38000, uint256S("0x001e9a2d2e2892b88e9998cf7b079b41d59dd085423a921fe8386cecc42287b8"))
            (  362210, uint256S("0x00023d5c074a7c2ccf130dac34b2b6f77e3c4466cfed0b72c3f3715157c92949"))
            (  423000, uint256S("0x000d04b28067fe99445961f795ee7436f1dbbffc3a045f6890868e605209d170"))
            (  467550, uint256S("0x0007f73f339ea99e920e83da38d7537ce7d0028d48e709c88b1b89adf521b4f9"))
            (  520000, uint256S("0x00052e65426a0ffbb90893208a6c89a82816abbed328fa2be5a647828609e61a"))
            (  595000, uint256S("0x0000da85ddc79fdd297e996d6b6b887fc5b345619b7a6726c496941dcf830966"))
            (  643000, uint256S("0x0000cabf39e3ac435d54b95c32e6173d6bb1b060066ecb7453d2146a0dd40947"))
            (  729000, uint256S("0x00013f6d5315f29094287bf0981b177098c5d467422bc4ab7764f88f11333f5f"))
            (  816500, uint256S("0x0004c69745c68058fb35b2a8e090887500f71f7e107f0fd6f3e57d21afa5fe76"))
            (  869828, uint256S("0x0009d4d6d27f523b76ef9ed76b4a4c5044d30b3a6248b0a7296bdc58a5524c05"))
            (  924840, uint256S("0x0007e7525b8958d387aedbfbc622feed4a82d7ecb1033a080af75dcb8933a453"))
            (  926224, uint256S("0x0001bbe15a4dc7b4c580ba3211c0d074d5716a0eb924d228440f88e0dfc23248")) // pre fork8
            (  926225, uint256S("0x0002032ec1b1cc65502e24959a3fb6ed04ff52ff67add53c90cddfeca6cd13c6")) // fork8 activation
            (  949700, uint256S("0x0001ec9be52a04c305335d0669bd2aa283248be6f274ab5280bd883d8b8db0d8"))
            ( 1021000, uint256S("0x000118d2f94a42758d0efa60d5a95f968a668b0d4669cd7ca0c20b95d1d187e8"))
            ( 1133000, uint256S("0x00022703828f9b9e76d2c11525d9fcc182b2119095b27c5f51081615b3132b11"))
            ( 1201000, uint256S("0x0004acc3f9f26a8314a59962219b23e3c7ed06cbec16893fb0ea8a993167a847"))
            ( 1216000, uint256S("0x000288327d649ba2a7d570c8e103cc2ed4a4d3a0581d0b4794fc2645756f9ef6"))
            ( 1232700, uint256S("0x00094f376533c408e24dccaa16dbab3e060aa98b5fddf19aa8af708157c81892"))
            ( 1262900, uint256S("0x0001e8e23d050a6d9aaff13605692333a048296a0e8945dc241a256eadbb79e4"))
            ( 1324900, uint256S("0x000505e8a3427bd01cb980d8b8c78125be7cc5e045a1fd4fa534c2ea5c5d3144"))
            ( 1364500, uint256S("0x0001cbed909e6f3acae5ee97bb7e25b952969db96819dbd98c03889753815efc"))
            ( 1405200, uint256S("0x00021862f286f715f7a0488873156ef355372f73b414fd95322c085da6d45360"))
            ( 1425300, uint256S("0x0005830d3cc95017da5f5ab2ce9846925f3c34ca7c60ea886cc09a6b97858c8d"))
            ( 1453200, uint256S("0x000311dd646c1e74902f56be31c241e37f9e452c774ea8a88729e9b25f4fe16c"))
            ( 1483500, uint256S("0x000654110f87f10f8638be34d85a52d4535dc4e6ae7ebd597a6977e212ebdd8b"))
            ( 1528500, uint256S("0x0006f8cd5b90d5dd8027123be8025d3e8ff5ff3e20ecbbd4482874ec2fdfb35d"))
            ( 1582300, uint256S("0x000f1341912640b8c68d9b6ae21983df52c23ecd69b00ed533d14aea820fb499"))
            ( 1636200, uint256S("0x00035bd39dec21ad02de6f06fbcf8cee8d7c3e9e9237252530dd00b22f814587"))
            ( 1688300, uint256S("0x0000478da67a73aec1fba00cbf8f7f2f762930bdf0084e44d4ab5dc84bdc81ad")),
            1748232906,     // * UNIX timestamp of last checkpoint block
            2640936,        // * total number of transactions between genesis and last checkpoint
                            //   (the tx=... number in the SetBestChain debug.log lines)
            901             // * estimated number of transactions per day after checkpoint
                            //   total number of tx / (checkpoint block height / (24 * 24))
        };

//  commented out - seems to make no sense but kept around for reference just in case
//        assert(vCommunityFundAddress.size() <= consensus.GetLastCommunityRewardBlockHeight());
    }
};
static CTestNetParams testNetParams;



static CChainParams *pCurrentParams = 0;

const CChainParams &Params() {
    assert(pCurrentParams);
    return *pCurrentParams;
}

CChainParams &Params(CBaseChainParams::Network network) {
    switch (network) {
        case CBaseChainParams::MAIN:
            return mainParams;
        case CBaseChainParams::TESTNET:
            return testNetParams;
        default:
            assert(false && "Unimplemented network");
            return mainParams;
    }
}

void SelectParams(CBaseChainParams::Network network) {
    SelectBaseParams(network);
    pCurrentParams = &Params(network);
    ForkManager::getInstance().selectNetwork(network);
}

bool SelectParamsFromCommandLine()
{
    CBaseChainParams::Network network = NetworkIdFromCommandLine();
    if (network == CBaseChainParams::MAX_NETWORK_TYPES)
        return false;

    SelectParams(network);
    return true;
}

int64_t CChainParams::MaxTipAge() const {
    if ( Params().NetworkIDString() == "regtest" )
    {
        return GetArg("-maxtipage", nMaxTipAge);
    }
    
    return nMaxTipAge;
}

// Block height must be >0 and <=last CF reward block height (note that after hfCommunityFundHeight hard fork CF reward is permanent)
// Index variable i ranges from 0 - (vCommunityFundAddress.size()-1)
std::string CChainParams::GetCommunityFundAddressAtHeight(int nHeight , Fork::CommunityFundType cfType) const {
    return ForkManager::getInstance().getCommunityFundAddress(nHeight,consensus._deprecatedGetLastCommunityRewardBlockHeight(), cfType);
}

// The community fund address is expected to be a multisig (P2SH) address
CScript CChainParams::GetCommunityFundScriptAtHeight(int nHeight, Fork::CommunityFundType cfType) const {
    assert(nHeight > 0);

    CBitcoinAddress address(GetCommunityFundAddressAtHeight(nHeight, cfType).c_str());
    assert(address.IsValid());
    assert(address.IsScript());
    CScriptID scriptID = get<CScriptID>(address.Get()); // Get() returns a boost variant
    CScript script = CScript() << OP_HASH160 << ToByteVector(scriptID) << OP_EQUAL;
    return script;
}
