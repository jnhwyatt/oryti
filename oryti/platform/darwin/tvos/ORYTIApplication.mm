/*
 *  Copyright (C) 2010-2018 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#import "platform/darwin/tvos/ORYTIApplication.h"

#import "platform/darwin/NSLogDebugHelpers.h"
#import "platform/darwin/tvos/PreflightHandler.h"
#import "platform/darwin/tvos/TVOSTopShelf.h"
#import "platform/darwin/tvos/ORYTIController.h"

#import <AVFoundation/AVFoundation.h>

@implementation ORYTIApplicationDelegate

- (ORYTIController*)orytiController
{
  return static_cast<ORYTIController*>(self.window.rootViewController);
}

#pragma mark - Shutdown Procedures

- (void)applicationWillResignActive:(UIApplication*)application
{
  // Occurs when Oryti is interrupted by something
  // (e.g. Siri triggered by user, Control center opened by user, Mutlitask opened by user ...)
}

- (void)applicationDidEnterBackground:(UIApplication*)application
{
  // Occurs when Oryti has been backgrounded
  // (e.g. when user uses remote to go to tvOS homescreen)
  // applicationWillResignActive() will always be called before this method
  if (application.applicationState == UIApplicationStateBackground)
  {
    // the app is turn into background, not in by screen lock which has app state inactive.
    [self.orytiController pauseAnimation];
    [self.orytiController enterBackground];
  }
}

- (void)applicationWillTerminate:(UIApplication*)application
{
  [self.orytiController stopAnimation];
}

#pragma mark - Startup Procedures

- (void)applicationDidBecomeActive:(UIApplication*)application
{
  // This function occurs:
  //  * on the first start of Oryti
  //  * when Oryti has been activated after being suspended by applicationWillResignActive()
  //  * when Oryti has been foregrounded after applicationDidEnterBackground()
}

- (void)applicationWillEnterForeground:(UIApplication*)application
{
  // Occurs only after an applicationDidEnterBackground()
  [self.orytiController resumeAnimation];
  [self.orytiController enterForeground];
}

- (BOOL)application:(UIApplication*)application
    didFinishLaunchingWithOptions:(NSDictionary*)launchOptions
{
  // check if apple removed our Cache folder first
  // this will trigger the restore if there is a backup available
  CPreflightHandler::CheckForRemovedCacheFolder();

  // This needs to run before anything does any CLog::Log calls
  // as they will directly cause guisetting to get accessed/created
  // via debug log settings.
  CPreflightHandler::MigrateUserdataXMLToNSUserDefaults();

  // UI setup
  self.window = [[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
  self.window.rootViewController = [ORYTIController new];
  [self.window makeKeyAndVisible];
  [self.orytiController startAnimation];

  // audio session setup
  auto audioSession = AVAudioSession.sharedInstance;
  NSError* err = nil;
  if (![audioSession setCategory:AVAudioSessionCategoryPlayback error:&err])
    NSLog(@"audioSession setCategory failed: %@", err);

  err = nil;
  if (![audioSession setMode:AVAudioSessionModeMoviePlayback error:&err])
    NSLog(@"audioSession setMode failed: %@", err);

  err = nil;
  if (![audioSession setActive:YES error:&err])
    NSLog(@"audioSession setActive failed: %@", err);

  return YES;
}

- (BOOL)application:(UIApplication*)app
            openURL:(NSURL*)url
            options:(NSDictionary<NSString*, id>*)options
{
  NSArray* urlComponents = [url.absoluteString componentsSeparatedByString:@"/"];
  NSString* action = urlComponents[2];
  if ([action isEqualToString:@"display"] || [action isEqualToString:@"play"])
    CTVOSTopShelf::GetInstance().HandleTopShelfUrl(url.absoluteString.UTF8String, true);
  return YES;
}
@end

static void SigPipeHandler(int s)
{
  NSLog(@"We Got a Pipe Signal: %d____________", s);
}

int main(int argc, char* argv[])
{
  @autoreleasepool
  {
    signal(SIGPIPE, SigPipeHandler);

    int retVal = 0;
    @try
    {
      retVal =
          UIApplicationMain(argc, argv, nil, NSStringFromClass([ORYTIApplicationDelegate class]));
    }
    @catch (id theException)
    {
      ELOG(@"%@", theException);
    }
    @finally
    {
      ILOG(@"This always happens.");
    }

    return retVal;
  }
}
